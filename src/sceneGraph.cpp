#include "sceneGraph.h"

// There is no need of a prevTransform since objects don't move
void render(const SceneGraphNode& root, const glm::mat4& transform, const glm::mat4& view, const glm::mat4& prevView) {
    const auto modelMatrix{ root.transform * transform };
    const auto modelViewMatrix{ view * modelMatrix };
    const auto prevModelViewMatrix { prevView * modelMatrix };

    for(const auto& mesh : root.meshes) {
        glUniformMatrix4fv(1, 1, GL_FALSE, glm::value_ptr(modelViewMatrix));
        glUniformMatrix4fv(2, 1, GL_FALSE, glm::value_ptr(prevModelViewMatrix));
        glUniform1ui(3, mesh.textureOffset);
        glDrawElementsBaseVertex(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT,
            reinterpret_cast<const void*>(mesh.indexByteOffset), mesh.vertexOffset);
    }

    for(const auto& child : root.children) {
        render(*child, modelMatrix, view, prevView);
    }
}
