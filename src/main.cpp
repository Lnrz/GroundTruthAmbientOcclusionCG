#include <iostream>
#include "window.h"
#include "resourceManager.h"
#include "loader.h"
#include "shader.h"
#include "camera.h"
#include "settings.h"
#include "menu.h"

#if _WIN32
// Choose dGPU over iGPU, works only in Windows
extern "C" {
    __declspec(dllexport) unsigned long NvOptimusEnablement = 1;
    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif

[[noreturn]]
void printUsage() {
    std::cout << R"(Program usage:
AmbientOcclusion.exe model_path
"model_path" is the path to the model to load.

N.B.
The shaders directory is assumed to be in the same directory of the executable!

The model loader is quite simple, it expects every model in the scene to have an albedo, normal and orm textures and a unique set of uv coordinates.
If a texture is missing it resorts to its default.
It also expects the textures to be stored uncompressed in RGBA8 format or compressed in a format handled by stb_image.
)";
    exit(0);
}

void initializeGpuData(ResourceManager& resourceManager, const Settings& settings, const Camera& camera, const Shader& geometryProgram, const Shader& renderProgram) {
    glProgramUniformMatrix4fv(geometryProgram.getProgram(), 0, 1, GL_FALSE, glm::value_ptr(camera.getPerspectiveMatrix()));
    glProgramUniform1i(renderProgram.getProgram(), 0, static_cast<int>(settings.mode));
    glProgramUniform1i(renderProgram.getProgram(), 1, static_cast<int>(settings.isRestoreEnergyEnabled));
    resourceManager.initializeCameraUbo(camera.getCameraData());
    resourceManager.initializeGtaoParameters(settings.gtaoParams);
    resourceManager.initializeReprojectionParameters(settings.reprojectionParams);
    resourceManager.initializeFilterParameters(settings.filterParams);
}

void updateGpuData(const Window& window, ResourceManager& resourceManager, const Settings& settings, const MenuUpdates& menuUpdates, const Camera& camera, const Shader& geometryProgram, const Shader& renderProgram) {
    if (window.hasBeenResized) {
        glProgramUniformMatrix4fv(geometryProgram.getProgram(), 0, 1, GL_FALSE, glm::value_ptr(camera.getPerspectiveMatrix()));
        resourceManager.updateCameraUbo(camera.getCameraData());
    }
    if (menuUpdates.isGtaoUpdated || window.hasBeenResized) resourceManager.updateGtaoParameters(settings.gtaoParams);
    if (menuUpdates.isReprojectionUpdated) resourceManager.updateReprojectionParameters(settings.reprojectionParams);
    if (menuUpdates.isFilterUpdated) resourceManager.updateFilterParameters(settings.filterParams);
    if (menuUpdates.isRenderModeUpdated) glProgramUniform1i(renderProgram.getProgram(), 0, static_cast<int>(settings.mode));
    if (menuUpdates.isRestoreEnergyUpdated) glProgramUniform1i(renderProgram.getProgram(), 1, static_cast<int>(settings.isRestoreEnergyEnabled));
}

void geometryPass(const Window& window, const ResourceManager& resourceManager, const SceneGraphNode& root, const Shader& geometryProgram, const glm::mat4& viewMatrix, const glm::mat4& prevViewMatrix) {
    glBindVertexArray(resourceManager.getVAO());
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, resourceManager.getSSBO());
    glBindFramebuffer(GL_FRAMEBUFFER, window.getGBuffer());
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glUseProgram(geometryProgram.getProgram());
    render(root, { 1.f }, viewMatrix, prevViewMatrix);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, 0);
    glDisable(GL_DEPTH_TEST);
}

void gtaoPass(const Window& window, const ResourceManager& resourceManager, const Shader& gtaoProgram, const uint32_t frameIndex) {
    glUseProgram(gtaoProgram.getProgram());
    glUniform1ui(0, 288 * (frameIndex % 64)); // from XeGTAO
    // Camera UBO is assumed to be bound at binding 0
    glBindBufferBase(GL_UNIFORM_BUFFER, 1, resourceManager.getGtaoUBO());
    glBindTextureUnit(0, window.getDepthBuffer());
    glBindImageTexture(0, window.getNormalBuffer(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_RG16F);
    glBindImageTexture(1, window.getAoBuffer(), 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_R16F);
    glDispatchCompute((window.getWidth() + 15) / 16, (window.getHeight() + 15) / 16, 1);
    glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
    glBindBufferBase(GL_UNIFORM_BUFFER, 1, 0);
    glBindTextureUnit(0, 0);
    glBindImageTextures(0, 2, nullptr);
}

void reprojectionPass(const Window& window, const ResourceManager& resourceManager, const Shader& reprojectionProgram) {
    glUseProgram(reprojectionProgram.getProgram());
    // Camera UBO is assumed to be bound at binding 0
    glBindBufferBase(GL_UNIFORM_BUFFER, 1, resourceManager.getReprojectionUBO());
    glBindImageTexture(0, window.getAoBuffer(), 0, GL_FALSE, 0, GL_READ_WRITE, GL_R16F);
    glBindImageTexture(1, window.getNormalBuffer(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_RG16F);
    glBindImageTexture(2, window.getDepthBuffer(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_R32F);
    glBindImageTexture(3, window.getMotionField(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_RG16F);
    glBindImageTexture(4, window.getNormalHistory(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_RG16F);
    glBindImageTexture(5, window.getDepthHistory(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_R32F);
    glBindTextureUnit(0, window.getAoHistory());
    glDispatchCompute((window.getWidth() + 15) / 16, (window.getHeight() + 15) / 16, 1);
    glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
    glBindBufferBase(GL_UNIFORM_BUFFER, 1, 0);
    glBindImageTextures(0, 6, nullptr);
    glBindTextureUnit(0, 0);
}

void filterPass(const Window& window, const ResourceManager& resourceManager, const Shader& filterProgram) {
    glUseProgram(filterProgram.getProgram());
    // Camera UBO is assumed to be bound at binding 0
    glBindBufferBase(GL_UNIFORM_BUFFER, 1, resourceManager.getFilterUBO());
    glBindImageTexture(0, window.getAoBuffer(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_R16F);
    glBindImageTexture(1, window.getDepthBuffer(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_R32F);
    glBindImageTexture(2, window.getAoHistory(), 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_R16F);
    glDispatchCompute((window.getWidth() + 15) / 16, (window.getHeight() + 15) / 16, 1);
    glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
    glBindBufferBase(GL_UNIFORM_BUFFER, 1, 0);
    glBindImageTextures(0, 3, nullptr);
}

void renderPass(const Window& window, const ResourceManager& resourceManager, const Shader& renderProgram, const Settings& settings) {
    glBindVertexArray(resourceManager.getEmptyVAO());
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // Camera UBO is assumed to be bound at binding 0
    glClear(GL_COLOR_BUFFER_BIT);
    std::array renderTextures{
        window.getAlbedoBuffer(),
        window.getNormalBuffer(),
        window.getOmrBuffer(),
        window.getDepthBuffer(),
        (settings.isFilterEnabled)? window.getAoHistory() : window.getAoBuffer()
    };
    glBindTextures(0, renderTextures.size(), renderTextures.data());
    glUseProgram(renderProgram.getProgram());
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindTextures(0, renderTextures.size(), nullptr);
}

int main(int argc, char** argv) {
    if (argc < 2) printUsage();
    const auto shadersDir{ std::filesystem::path{ argv[0] }.replace_filename("shaders") };
    const std::filesystem::path modelPath{ argv[1] };
    Window window{ 1080, 720, "Ambient Occlusion Project" };
    Camera camera{ { 0., .5, 0. }, 0, 0, .01, .6, 60. };
    camera.update(window);
    Settings settings{};
    settings.gtaoParams.pixelSize = camera.getPixelSize();
    Menu menu{};
    ResourceManager resourceManager;
    const Shader geometryProgram{ shadersDir / "geometry.vert", shadersDir / "geometry.frag" };
    const Shader renderProgram{ shadersDir / "render.vert", shadersDir / "render.frag" };
    const Shader gtaoProgram{ shadersDir / "gtao.comp" };
    const Shader reprojectionProgram{ shadersDir / "temporalReprojection.comp" };
    const Shader filterProgram{ shadersDir / "bilateralFilter.comp" };
    Loader loader;
    SceneGraphNode root;
    loader.load(modelPath.string(), root, resourceManager);

    initializeGpuData(resourceManager, settings, camera, geometryProgram, renderProgram);
    glClearColor(0.f, 0.f, 0.f, 1.f);
    glClearDepth(1.f);
    // the camera UBO is always bound to binding 0
    glBindBufferBase(GL_UNIFORM_BUFFER, 0, resourceManager.getCameraUBO());
    uint32_t frameIndex{ 0 };
    glm::mat4 prevViewMatrix{ camera.getViewMatrix() };
    while(!window.shouldClose()) {
        glfwPollEvents();
        if (window.hasBeenIconified) {
            glfwWaitEvents();
            continue;
        }
        if (window.hasBeenResized) {
            window.update();
            camera.update(window);
            settings.gtaoParams.pixelSize = camera.getPixelSize();
        }
        const auto menuUpdates{ menu.draw(settings) };
        if (!menu.wantInput()) camera.processInput(window);

        updateGpuData(window, resourceManager, settings, menuUpdates, camera, geometryProgram, renderProgram);
        const glm::mat4 viewMatrix{ camera.getViewMatrix() };
        geometryPass(window, resourceManager, root, geometryProgram, viewMatrix, prevViewMatrix);
        prevViewMatrix = viewMatrix;
        gtaoPass(window, resourceManager, gtaoProgram, frameIndex);
        if (settings.isReprojectionEnabled) reprojectionPass(window, resourceManager, reprojectionProgram);
        if (settings.isFilterEnabled) filterPass(window, resourceManager, filterProgram);
        renderPass(window, resourceManager, renderProgram, settings);
        menu.render();

        window.swapBuffers();
        window.hasBeenResized = false;
        frameIndex++;
    }

    return 0;
}