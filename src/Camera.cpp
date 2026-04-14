#include "Camera.h"

#include <algorithm>

#include <glm/geometric.hpp>

Camera::Camera() = default;

void Camera::update(float dt, const glm::vec3& playerPos) {
    target_ = playerPos;

    const float yawRad = glm::radians(yaw_);
    const float pitchRad = glm::radians(pitch_);

    glm::vec3 dynamicOffset = offset_;
    dynamicOffset.x = std::sin(yawRad) * std::cos(pitchRad) * offset_.z;
    dynamicOffset.z = std::cos(yawRad) * std::cos(pitchRad) * offset_.z;
    dynamicOffset.y = std::sin(pitchRad) * offset_.z + offset_.y;

    const glm::vec3 desired = target_ + dynamicOffset;
    const float t = std::clamp(followSmooth_ * dt, 0.0f, 1.0f);
    position_ = glm::mix(position_, desired, t);
}

void Camera::processMouse(float xOffset, float yOffset) {
    yaw_ += xOffset * mouseSensitivity_;
    pitch_ += yOffset * mouseSensitivity_;
    pitch_ = std::clamp(pitch_, -20.0f, 80.0f);
}

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(position_, target_, glm::vec3(0.0f, 1.0f, 0.0f));
}
