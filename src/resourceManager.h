#ifndef CGPROJECT_RESOURCEMANAGER_H
#define CGPROJECT_RESOURCEMANAGER_H

#include <glad/glad.h>
#include <vector>
#include "cameraData.h"
#include "gtaoParameters.h"
#include  "temporalReprojectionParameters.h"
#include "bilateralFilterParameters.h"

class ResourceManager {
public:
    using TexturesHandles = std::vector<GLuint64>;
    using Textures = std::vector<GLuint>;

    ResourceManager();
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager(ResourceManager&&) = delete;
    ~ResourceManager();

    ResourceManager& operator=(const ResourceManager&) = delete;
    ResourceManager& operator=(ResourceManager&&) = delete;

    void setVerticesData(GLsizeiptr size, const std::byte* data);
    void setIndices(GLsizeiptr size, const std::byte* data);
    void setTextures(Textures&& texs);
    void setHandles(TexturesHandles&& hdls);
    void initializeCameraUbo(const CameraData& cameraData);
    void updateCameraUbo(const CameraData& cameraData);
    void initializeGtaoParameters(const GtaoParameters& params);
    void updateGtaoParameters(const GtaoParameters& params);
    void initializeReprojectionParameters(const TemporalReprojectionParameters& params);
    void updateReprojectionParameters(const TemporalReprojectionParameters& params);
    void initializeFilterParameters(const BilateralFilterParameters& params);
    void updateFilterParameters(const BilateralFilterParameters& params);

    [[nodiscard]]
    GLuint getVAO() const;
    [[nodiscard]]
    GLuint getSSBO() const;
    [[nodiscard]]
    GLuint getEmptyVAO() const;
    [[nodiscard]]
    GLuint getCameraUBO() const;
    [[nodiscard]]
    GLuint getGtaoUBO() const;
    [[nodiscard]]
    GLuint getReprojectionUBO() const;
    [[nodiscard]]
    GLuint getFilterUBO() const;
    [[nodiscard]]
    GLuint64 getDefaultBase() const;
    [[nodiscard]]
    GLuint64 getDefaultNormal() const;
    [[nodiscard]]
    GLuint64 getDefaultORM() const;

private:
    GLuint vao, emptyVao;
    GLuint vbo, ebo, ssbo;
    GLuint cameraUbo;
    GLuint gtaoParamsUbo;
    GLuint reprojectionParamsUbo;
    GLuint filterParamsUbo;
    TexturesHandles handles;
    Textures textures;
    GLuint defaultBaseTexture, defaultNormalTexture, defaultORMTexture;
    GLuint64 defaultBaseHandle, defaultNormalHandle, defaultORMHandle;

    void setVAO();
    void makeDefaultTextures();
    void makeDefaultTexture(GLuint& texture, GLuint64& handle, const void* data);
};

#endif //CGPROJECT_RESOURCEMANAGER_H