#include "resourceManager.h"

#include <array>
#include <ranges>
#include "vertexData.h"

ResourceManager::ResourceManager() {
    std::array<GLuint, 2> vaos{};
    glCreateVertexArrays(vaos.size(), vaos.data());
    vao = vaos[0];
    emptyVao = vaos[1];
    std::array<GLuint, 7> buffers{};
    glCreateBuffers(buffers.size(), buffers.data());
    vbo = buffers[0];
    ebo = buffers[1];
    ssbo = buffers[2];
    cameraUbo = buffers[3];
    gtaoParamsUbo = buffers[4];
    reprojectionParamsUbo = buffers[5];
    filterParamsUbo = buffers[6];
    setVAO();
    makeDefaultTextures();
}

ResourceManager::~ResourceManager() {
    const std::array vaos{vao, emptyVao};
    glDeleteVertexArrays(vaos.size(), vaos.data());
    const std::array buffers{ vbo, ebo, ssbo, cameraUbo, gtaoParamsUbo, reprojectionParamsUbo, filterParamsUbo };
    glDeleteBuffers(buffers.size(), buffers.data());
    for (const auto handle : handles) {
        glMakeTextureHandleNonResidentARB(handle);
        glMakeTextureHandleNonResidentARB(defaultBaseHandle);
        glMakeTextureHandleNonResidentARB(defaultNormalHandle);
        glMakeTextureHandleNonResidentARB(defaultORMHandle);
    }
    glDeleteTextures(static_cast<GLsizei>(textures.size()), textures.data());
    const std::array defaultTextures{ defaultBaseTexture, defaultNormalTexture, defaultORMTexture };
    glDeleteTextures(static_cast<GLsizei>(defaultTextures.size()), defaultTextures.data());
}

void ResourceManager::setVerticesData(const GLsizeiptr size, const std::byte *data) {
    glNamedBufferStorage(vbo, size, data, 0);
}

void ResourceManager::setIndices(const GLsizeiptr size, const std::byte *data) {
    glNamedBufferStorage(ebo, size, data, 0);
}

void ResourceManager::setTextures(Textures&& texs) {
    textures = std::move(texs);
}

void ResourceManager::setHandles(TexturesHandles&& hdls) {
    handles = std::move(hdls);
    glNamedBufferStorage(ssbo, static_cast<GLsizeiptr>(sizeof(GLuint64) * handles.size()), handles.data(), 0);
}

void ResourceManager::initializeCameraUbo(const CameraData& cameraData) {
    glNamedBufferStorage(cameraUbo, static_cast<GLsizeiptr>(sizeof(CameraData)), &cameraData, GL_DYNAMIC_STORAGE_BIT);
}

void ResourceManager::updateCameraUbo(const CameraData &cameraData) {
    glNamedBufferSubData(cameraUbo, 0, static_cast<GLsizeiptr>(sizeof(CameraData)), &cameraData);
}

void ResourceManager::initializeGtaoParameters(const GtaoParameters& params) {
    glNamedBufferStorage(gtaoParamsUbo, static_cast<GLsizeiptr>(sizeof(GtaoParameters)), &params, GL_DYNAMIC_STORAGE_BIT);
}

void ResourceManager::updateGtaoParameters(const GtaoParameters& params) {
    glNamedBufferSubData(gtaoParamsUbo, 0, static_cast<GLsizeiptr>(sizeof(GtaoParameters)), &params);
}

void ResourceManager::initializeReprojectionParameters(const TemporalReprojectionParameters &params) {
    glNamedBufferStorage(reprojectionParamsUbo, static_cast<GLsizeiptr>(sizeof(TemporalReprojectionParameters)), &params, GL_DYNAMIC_STORAGE_BIT);
}

void ResourceManager::updateReprojectionParameters(const TemporalReprojectionParameters &params) {
    glNamedBufferSubData(reprojectionParamsUbo, 0, static_cast<GLsizeiptr>(sizeof(TemporalReprojectionParameters)), &params);
}

void ResourceManager::initializeFilterParameters(const BilateralFilterParameters& params) {
    glNamedBufferStorage(filterParamsUbo, static_cast<GLsizeiptr>(sizeof(BilateralFilterParameters)), &params, GL_DYNAMIC_STORAGE_BIT);
}

void ResourceManager::updateFilterParameters(const BilateralFilterParameters& params) {
    glNamedBufferSubData(filterParamsUbo, 0, static_cast<GLsizeiptr>(sizeof(BilateralFilterParameters)), &params);
}

GLuint ResourceManager::getVAO() const { return vao; }

GLuint ResourceManager::getSSBO() const { return ssbo; }

GLuint ResourceManager::getEmptyVAO() const { return emptyVao; }

GLuint ResourceManager::getCameraUBO() const { return cameraUbo; }

GLuint ResourceManager::getGtaoUBO() const { return gtaoParamsUbo; }

GLuint ResourceManager::getReprojectionUBO() const { return reprojectionParamsUbo; }

GLuint ResourceManager::getFilterUBO() const { return filterParamsUbo; }

GLuint64 ResourceManager::getDefaultBase() const { return defaultBaseHandle; }

GLuint64 ResourceManager::getDefaultNormal() const { return defaultNormalHandle; }

GLuint64 ResourceManager::getDefaultORM() const { return defaultORMHandle; }

void ResourceManager::setVAO() {
    glEnableVertexArrayAttrib(vao, 0);
    glVertexArrayAttribFormat(vao, 0, 3, GL_FLOAT, GL_FALSE, offsetof(VertexData, position));
    glVertexArrayAttribBinding(vao, 0, 0);
    glEnableVertexArrayAttrib(vao, 1);
    glVertexArrayAttribFormat(vao, 1, 3, GL_FLOAT, GL_FALSE, offsetof(VertexData, normal));
    glVertexArrayAttribBinding(vao, 1, 0);
    glEnableVertexArrayAttrib(vao, 2);
    glVertexArrayAttribFormat(vao, 2, 3, GL_FLOAT, GL_FALSE, offsetof(VertexData, tangent));
    glVertexArrayAttribBinding(vao, 2, 0);
    glEnableVertexArrayAttrib(vao, 3);
    glVertexArrayAttribFormat(vao, 3, 2, GL_FLOAT, GL_FALSE, offsetof(VertexData, uv));
    glVertexArrayAttribBinding(vao, 3, 0);
    glVertexArrayVertexBuffer(vao, 0, vbo, 0, sizeof(VertexData));
    glVertexArrayElementBuffer(vao, ebo);
}

void ResourceManager::makeDefaultTextures() {
    std::array<GLuint, 3> defaultTextures{};
    glCreateTextures(GL_TEXTURE_2D, defaultTextures.size(), defaultTextures.data());
    defaultBaseTexture = defaultTextures[0];
    defaultNormalTexture = defaultTextures[1];
    defaultORMTexture = defaultTextures[2];

    std::array<uint8_t, 4> pixels{ 160, 32, 240, 255 };
    makeDefaultTexture(defaultBaseTexture, defaultBaseHandle, pixels.data());
    pixels = { 128, 128, 255, 255 };
    makeDefaultTexture(defaultNormalTexture, defaultNormalHandle, pixels.data());
    pixels = { 255, 128, 0, 255 };
    makeDefaultTexture(defaultORMTexture, defaultORMHandle, pixels.data());
}

void ResourceManager::makeDefaultTexture(GLuint& texture, GLuint64& handle, const void* data) {
    glTextureStorage2D(texture, 1, GL_RGBA8, 1, 1);
    glTextureSubImage2D(texture, 0, 0, 0, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    handle = glGetTextureHandleARB(texture);
    glMakeTextureHandleResidentARB(handle);
}
