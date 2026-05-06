#ifndef CGPROJECT_LOADER_H
#define CGPROJECT_LOADER_H

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include "resourceManager.h"
#include "sceneGraph.h"
#include "vertexData.h"

class Loader {
public:
    void load(const std::string& path, SceneGraphNode& root, ResourceManager& resourceManager);

private:
    Assimp::Importer importer{};
    std::vector<VertexData> verticesData;
    std::vector<uint32_t> indices;
    std::vector<GLuint> textures;
    std::vector<GLuint64> handles;

    void loadNode(SceneGraphNode& parent, const aiScene& scene, const aiNode& node, const ResourceManager& resourceManager);
    void loadImage(const aiMaterial& material, const aiScene& scene, aiTextureType type, GLenum internalFormat);
};

#endif //CGPROJECT_LOADER_H