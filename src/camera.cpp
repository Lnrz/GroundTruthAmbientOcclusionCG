#include "camera.h"

#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>


Camera::Camera() : Camera({}, .0, .0, .01, .6, 60.) {}

Camera::Camera(const glm::vec3 position, const float yaw, const float pitch, const float speed, const float turnSpeed, const float fov)
    : position{ position }, yaw{ yaw }, pitch{ pitch }, speed{ speed }, turnSpeed{ turnSpeed }, fov{ fov } {}

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(position, position + getForward(), { 0, 1, 0 });
}

glm::mat4 Camera::getPerspectiveMatrix() const {
    return glm::perspective(glm::radians(fov), aspectRatio, zNear, zFar);
}

glm::vec2 Camera::getPixelSize() const {
    const float tanHalfFov{ glm::tan(fov / 2.f) };
    return {
        2 * tanHalfFov * aspectRatio / static_cast<float>(width),
        2 * tanHalfFov / static_cast<float>(height),
    };
}

void Camera::update(const Window& window) {
    width = window.getWidth();
    height = window.getHeight();
    aspectRatio = window.getAspectRatio();
}

void Camera::processInput(const Window &window) {
    const auto forward{ getForward() };
    const auto right{ getRight() };
    const auto up{ getUp() };

    if (window.getKeyState(GLFW_KEY_W) == GLFW_PRESS) {
        position += speed * forward;
    }
    if (window.getKeyState(GLFW_KEY_S) == GLFW_PRESS) {
        position -= speed * forward;
    }
    if (window.getKeyState(GLFW_KEY_D) == GLFW_PRESS) {
        position += speed * right;
    }
    if (window.getKeyState(GLFW_KEY_A) == GLFW_PRESS) {
        position -= speed * right;
    }
    if (window.getKeyState(GLFW_KEY_E) == GLFW_PRESS) {
        position += speed * up;
    }
    if (window.getKeyState(GLFW_KEY_Q) == GLFW_PRESS) {
        position -= speed * up;
    }
    if (window.getKeyState(GLFW_KEY_UP) == GLFW_PRESS) {
        pitch += turnSpeed;
    }
    if (window.getKeyState(GLFW_KEY_DOWN) == GLFW_PRESS) {
        pitch -= turnSpeed;
    }
    if (window.getKeyState(GLFW_KEY_RIGHT) == GLFW_PRESS) {
        yaw += turnSpeed;
    }
    if (window.getKeyState(GLFW_KEY_LEFT) == GLFW_PRESS) {
        yaw -= turnSpeed;
    }

    pitch = glm::clamp(pitch, -89.f, 89.f);
}

CameraData Camera::getCameraData() const {
    // View rays have depth -1, in the shaders we just multiply by the reconstructed depth
    const float viewHalfHeight{ glm::tan(glm::radians(fov / 2)) };
    const float viewHalfWidth{ viewHalfHeight * aspectRatio };
    return {
        .A = - (zFar + zNear) / (zFar - zNear),
        .B = - (2 * zFar * zNear) / (zFar - zNear),
        .width = width,
        .height = height,
        .lowerLeftViewRay = {-viewHalfWidth, -viewHalfHeight, -1, 0},
        .upperLeftViewRay = {-viewHalfWidth, 3 * viewHalfHeight, -1, 0},
        .lowerRightViewRay = {3 * viewHalfWidth, -viewHalfHeight, -1, 0}
    };
}

glm::vec3 Camera::getForward() const {
    const auto yawRadians{ glm::radians(yaw) };
    const auto pitchRadians{ glm::radians(pitch) };
    return {
        glm::sin(yawRadians) * glm::cos(pitchRadians),
        glm::sin(pitchRadians),
        -glm::cos(yawRadians) * glm::cos(pitchRadians)
    };
}

glm::vec3 Camera::getRight() const {
    return glm::normalize(glm::cross(getForward(), { 0, 1, 0 }));
}

glm::vec3 Camera::getUp() const {
    return glm::cross(getRight(), getForward());
}
