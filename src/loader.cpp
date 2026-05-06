#include "loader.h"

#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <assimp/cimport.h>
#include <assimp/postprocess.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

void Loader::load(const std::string& path, SceneGraphNode& root, ResourceManager& resourceManager) {
    const auto scenePtr{ importer.ReadFile(path,
        aiProcess_Triangulate | aiProcess_CalcTangentSpace | aiProcess_JoinIdenticalVertices | aiProcess_FlipUVs)
    };
    if (!scenePtr) {
        std::cerr << "An error occurred while loading the file " << path << std::endl;
        std::cerr << importer.GetErrorString() << std::endl;
        exit(-1);
    }
    if (!scenePtr->mRootNode) {
        std::cerr << "The file " << path << " has no root node"  << std::endl;
        exit(-1);
    }

    loadNode(root, *scenePtr, *scenePtr->mRootNode, resourceManager);
    resourceManager.setVerticesData(static_cast<GLsizeiptr>(sizeof(VertexData) * verticesData.size()),
        reinterpret_cast<const std::byte*>(verticesData.data()));
    resourceManager.setIndices(static_cast<GLsizeiptr>(sizeof(uint32_t) * indices.size()),
        reinterpret_cast<const std::byte*>(indices.data()));
    resourceManager.setTextures(std::move(textures));
    resourceManager.setHandles(std::move(handles));

    importer.FreeScene();
    verticesData.clear();
    indices.clear();
    textures.clear();
    handles.clear();
}

void Loader::loadNode(SceneGraphNode& parent, const aiScene& scene, const aiNode& node, const ResourceManager& resourceManager) {
    auto sgNode{ std::make_unique<SceneGraphNode>() };
    sgNode->parent = &parent;
    sgNode->transform = glm::transpose(glm::make_mat4(&node.mTransformation.a1));

    std::cout << "Loading " << node.mName.C_Str() << std::endl;

    for (int i{ 0 }; i < node.mNumMeshes; i++) {
        const auto& mesh{ *scene.mMeshes[node.mMeshes[i]] };
        sgNode->meshes.push_back({
            .indexByteOffset = indices.size() * sizeof(uint32_t),
            .vertexOffset = static_cast<GLint>(verticesData.size()),
            .textureOffset = static_cast<uint32_t>(handles.size()), // using handles to set texture index offset
            .indexCount = static_cast<GLsizei>(mesh.mNumFaces * 3)
        });

        for (int j{ 0 }; j < mesh.mNumVertices; j++) {
            verticesData.push_back({
                .position = { mesh.mVertices[j].x, mesh.mVertices[j].y, mesh.mVertices[j].z },
                .normal = { mesh.mNormals[j].x, mesh.mNormals[j].y, mesh.mNormals[j].z },
                .tangent = { mesh.mTangents[j].x, mesh.mTangents[j].y, mesh.mTangents[j].z },
                .uv = { mesh.mTextureCoords[0][j].x, mesh.mTextureCoords[0][j].y }
            });
        }

        for (int j{ 0 }; j < mesh.mNumFaces; j++) {
            indices.push_back(mesh.mFaces[j].mIndices[0]);
            indices.push_back(mesh.mFaces[j].mIndices[1]);
            indices.push_back(mesh.mFaces[j].mIndices[2]);
        }

        // TODO: check for same uv if not raise error
        const auto& material{ *scene.mMaterials[mesh.mMaterialIndex] };
        if (material.GetTextureCount(aiTextureType_BASE_COLOR) != 0) {
            loadImage(material, scene, aiTextureType_BASE_COLOR, GL_SRGB8_ALPHA8);
        } else {
            handles.push_back(resourceManager.getDefaultBase());
            std::cout << "  Using default base texture" << std::endl;
        }
        if (material.GetTextureCount(aiTextureType_NORMALS) != 0) {
            loadImage(material, scene, aiTextureType_NORMALS, GL_RGBA8);
        } else {
            handles.push_back(resourceManager.getDefaultNormal());
            std::cout << "  Using default normal texture" << std::endl;
        }
        if (material.GetTextureCount(aiTextureType_GLTF_METALLIC_ROUGHNESS) != 0) {
            loadImage(material, scene, aiTextureType_GLTF_METALLIC_ROUGHNESS, GL_RGBA8);
        } else {
            handles.push_back(resourceManager.getDefaultORM());
            std::cout << "  Using default orm texture" << std::endl;
        }
    }

    for (int i{ 0 }; i < node.mNumChildren; i++) {
        loadNode(*sgNode, scene, *node.mChildren[i], resourceManager);
    }

    parent.children.emplace_back(std::move(sgNode));
}

void Loader::loadImage(const aiMaterial &material, const aiScene &scene, const aiTextureType type, const GLenum internalFormat) {
    aiString str;
    material.GetTexture(type, 0, &str);
    const auto embeddedTexPtr{ scene.GetEmbeddedTexture(str.C_Str()) };

    GLint texWidth{}, texHeight{};
    GLenum format{};
    const void* data{};
    bool freeData{};
    // TODO: load textures once
    // TODO: handle different compression formats better
    // TODO: handle different channels formats better
    if (!embeddedTexPtr) {
        int channels{};
        data = stbi_load(str.C_Str(), &texWidth, &texHeight, &channels, 4);
        if (!data) {
            std::cerr << stbi_failure_reason() << std::endl;
            exit(-1);
        }
        freeData = true;
        format = GL_RGBA;
    } else if (embeddedTexPtr->mHeight != 0) {
        texWidth = static_cast<GLint>(embeddedTexPtr->mWidth);
        texHeight = static_cast<GLint>(embeddedTexPtr->mHeight);
        if (strcmp(embeddedTexPtr->achFormatHint, "RGBA8888") != 0) {
            std::cerr << "Format of embedded texture is not RGBA888 but " << embeddedTexPtr->achFormatHint << std::endl;
            exit(-1);
        }
        format = GL_RGBA;
        data = embeddedTexPtr->pcData;
    } else {
        int channels{};
        data = stbi_load_from_memory(reinterpret_cast<const stbi_uc*>(embeddedTexPtr->pcData),
            static_cast<int>(embeddedTexPtr->mWidth), &texWidth, &texHeight, &channels, 4);
        if (!data) {
            std::cerr << stbi_failure_reason() << std::endl;
            exit(-1);
        }
        freeData = true;
        format = GL_RGBA;
    }

    GLuint textureGL;
    glCreateTextures(GL_TEXTURE_2D, 1, &textureGL);
    const int levelNum{ static_cast<int>(glm::log2(static_cast<float>(glm::min(texWidth, texHeight)))) };
    glTextureStorage2D(textureGL, 1 + levelNum, internalFormat, texWidth, texHeight);
    glTextureSubImage2D(textureGL, 0, 0, 0, texWidth, texHeight, format, GL_UNSIGNED_BYTE, data);
    glGenerateTextureMipmap(textureGL);
    glTextureParameteri(textureGL, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(textureGL, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    const auto handle{ glGetTextureHandleARB(textureGL) };
    glMakeTextureHandleResidentARB(handle);

    textures.push_back(textureGL);
    handles.push_back(handle);
    if (freeData) stbi_image_free(const_cast<void*>(data));
}
