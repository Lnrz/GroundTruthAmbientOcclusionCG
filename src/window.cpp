#include "window.h"

#include <iostream>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

void iconifyCallback(GLFWwindow* win, const int iconified) {
    const auto window{ static_cast<Window*>(glfwGetWindowUserPointer(win)) };
    window->hasBeenIconified = iconified == GLFW_TRUE;
};

void resizeCallback(GLFWwindow* win, const int width, const int height) {
    const auto window{ static_cast<Window*>(glfwGetWindowUserPointer(win)) };
    window->hasBeenResized = true;
}

Window::Window(const int width, const int height, const std::string& title)
    : width{ width }, height{ height } {
    glfwInit();
    createWindow(title);
    glfwSetWindowUserPointer(window, this);
    glfwSetWindowIconifyCallback(window, iconifyCallback);
    glfwSetFramebufferSizeCallback(window, resizeCallback);
    updateContext();
    glViewport(0, 0, width, height);
    setupGui();
    createGBuffer();
    createBuffers();
}

Window::~Window() {
    glDeleteFramebuffers(1, &gBuffer);
    destroyBuffers();
    destroyGui();
    glfwDestroyWindow(window);
    glfwTerminate();
}

int Window::getWidth() const { return width; }

int Window::getHeight() const { return height; }

float Window::getAspectRatio() const { return static_cast<float>(width) / static_cast<float>(height); }

GLuint Window::getGBuffer() const { return gBuffer; }

GLuint Window::getAlbedoBuffer() const { return albedoBuffer; }

GLuint Window::getOmrBuffer() const { return omrBuffer; }

GLuint Window::getNormalBuffer() const { return normalBuffers[currentIndex]; }

GLuint Window::getNormalHistory() const { return normalBuffers[getNextBufferIndex()]; }

GLuint Window::getMotionField() const { return motionField; }

GLuint Window::getDepthBuffer() const { return depthBuffers[currentIndex]; }

GLuint Window::getDepthHistory() const { return depthBuffers[getNextBufferIndex()]; }

GLuint Window::getAoBuffer() const { return aoBuffers[currentIndex]; }

GLuint Window::getAoHistory() const { return aoBuffers[getNextBufferIndex()]; }

int Window::getKeyState(const int key) const { return glfwGetKey(window, key); }

bool Window::shouldClose() const { return glfwWindowShouldClose(window); }

void Window::swapBuffers() {
    glfwSwapBuffers(window);
    currentIndex = getNextBufferIndex();
    glNamedFramebufferTexture(gBuffer, GL_COLOR_ATTACHMENT1, getNormalBuffer(), 0);
    glNamedFramebufferTexture(gBuffer, GL_DEPTH_ATTACHMENT, getDepthBuffer(), 0);
}

void Window::update() {
    int newWidth, newHeight;
    glfwGetFramebufferSize(window, &newWidth, &newHeight);

    if (newWidth == width && newHeight == height) return;
    width = newWidth;
    height = newHeight;
    destroyBuffers();

    if (hasBeenIconified) return;
    glViewport(0, 0, width, height);
    createBuffers();
}

int Window::getNextBufferIndex() const {
    return (currentIndex + 1) % indexCount;
}

void Window::createWindow(const std::string &title) {
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);

    if (!window) {
        const char* error;
        glfwGetError(&error);
        std::cerr << "GLFW failed to create the window" << std::endl;
        std::cerr << error << std::endl;
        exit(-1);
    }
}

void Window::updateContext() {
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        exit(-1);
    }
}

void Window::setupGui() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init();
}

void Window::createGBuffer() {
    glCreateFramebuffers(1, &gBuffer);
    std::array<GLenum, 4> attachments{
        GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2, GL_COLOR_ATTACHMENT3
    };
    glNamedFramebufferDrawBuffers(gBuffer, attachments.size(), attachments.data());
}

void Window::createBuffers() {
    std::array<GLuint, 9> buffers{};
    glCreateTextures(GL_TEXTURE_2D, buffers.size(), buffers.data());
    albedoBuffer = buffers[0];
    omrBuffer = buffers[1];
    motionField = buffers[2];
    normalBuffers[0] = buffers[3];
    normalBuffers[1] = buffers[4];
    depthBuffers[0] = buffers[5];
    depthBuffers[1] = buffers[6];
    aoBuffers[0] = buffers[7];
    aoBuffers[1] = buffers[8];

    setBuffer(albedoBuffer, GL_RGBA8, GL_COLOR_ATTACHMENT0);
    setBuffer(omrBuffer, GL_RGBA8, GL_COLOR_ATTACHMENT2);
    setBuffer(motionField, GL_RG16F, GL_COLOR_ATTACHMENT3);
    setBuffers(normalBuffers, GL_RG16F, GL_RG, 0.f);
    setBuffers(depthBuffers, GL_DEPTH_COMPONENT32, GL_DEPTH_COMPONENT, 1.f);
    setBuffers(aoBuffers, GL_R16F, GL_RED, 1.f);
    glNamedFramebufferTexture(gBuffer, GL_COLOR_ATTACHMENT1, getNormalBuffer(), 0);
    glNamedFramebufferTexture(gBuffer, GL_DEPTH_ATTACHMENT, getDepthBuffer(), 0);
}

void Window::setBuffer(const GLuint buffer, const GLenum format) {
    glTextureStorage2D(buffer, 1, format, width, height);
    glTextureParameteri(buffer, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(buffer, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
}

void Window::setBuffers(std::array<GLuint, indexCount>& buffers, const GLenum storageFormat, const GLenum clearFormat, const float clearValue) {
    for (const auto buffer : buffers) {
        setBuffer(buffer, storageFormat);
        glClearTexImage(buffer, 0, clearFormat, GL_FLOAT, &clearValue);
    }
}

void Window::setBuffer(const GLuint buffer, const GLenum format, const GLenum attachment) {
    setBuffer(buffer, format);
    glNamedFramebufferTexture(gBuffer, attachment, buffer, 0);
}

void Window::destroyGui() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void Window::destroyBuffers() {
    std::array buffers{
        albedoBuffer, omrBuffer, motionField,
        normalBuffers[0], normalBuffers[1],
        depthBuffers[0], depthBuffers[1],
        aoBuffers[0], aoBuffers[1]
    };
    glDeleteTextures(buffers.size(), buffers.data());
}
