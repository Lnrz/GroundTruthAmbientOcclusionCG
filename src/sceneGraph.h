#ifndef CGPROJECT_SCENEGRAPH_H
#define CGPROJECT_SCENEGRAPH_H

#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include "mesh.h"
#include "glm/gtc/type_ptr.hpp"

struct SceneGraphNode {
    using ParentNode = const SceneGraphNode*;
    using ChildrenNodes = std::vector<std::unique_ptr<SceneGraphNode>>;
    using Meshes = std::vector<Mesh>;

    glm::mat4 transform{ 1.f };
    Meshes meshes{};
    ParentNode parent{ nullptr };
    ChildrenNodes children{};
};

void render(const SceneGraphNode &root, const glm::mat4& transform, const glm::mat4& view, const glm::mat4& prevView);

#endif //CGPROJECT_SCENEGRAPH_H
