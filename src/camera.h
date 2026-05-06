#ifndef CGPROJECT_CAMERA_H
#define CGPROJECT_CAMERA_H

#include <glm/glm.hpp>
#include "window.h"
#include "cameraData.h"

class Camera {
public:
    Camera();
    Camera(glm::vec3 position, float yaw, float pitch, float speed, float turnSpeed, float fov);

    [[nodiscard]]
    glm::mat4 getViewMatrix() const;
    [[nodiscard]]
    glm::mat4 getPerspectiveMatrix() const;
    [[nodiscard]]
    glm::vec2 getPixelSize() const;

    void update(const Window& window);
    void processInput(const Window& window);

    [[nodiscard]]
    CameraData getCameraData() const;

private:
    glm::vec3 position;
    uint32_t width, height;
    float yaw, pitch;
    float speed, turnSpeed;
    float fov, aspectRatio;
    float zNear{ .1f }, zFar{ 100.f };

    [[nodiscard]]
    glm::vec3 getForward() const;
    [[nodiscard]]
    glm::vec3 getRight() const;
    [[nodiscard]]
    glm::vec3 getUp() const;
};

#endif //CGPROJECT_CAMERA_H