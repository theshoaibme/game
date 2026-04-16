#include "Camera.h"

#include <algorithm>

#include <glm/geometric.hpp>

Camera::Camera() = default;

void Camera::update(float dt, const glm::vec3& playerPos) {
    target_ = playerPos;

    if (mode_ == ViewMode::PERSPECTIVE_3D) {
        const float yawRad = glm::radians(yaw_);
        const float pitchRad = glm::radians(pitch_);

        glm::vec3 dynamicOffset = offset_;
        dynamicOffset.x = std::sin(yawRad) * std::cos(pitchRad) * offset_.z;
        dynamicOffset.z = std::cos(yawRad) * std::cos(pitchRad) * offset_.z;
        dynamicOffset.y = std::sin(pitchRad) * offset_.z + offset_.y;

        const glm::vec3 desired = target_ + dynamicOffset;
        const float t = std::clamp(followSmooth_ * dt, 0.0f, 1.0f);
        position_ = glm::mix(position_, desired, t);
    } else {
        // Ortho 2.5D view - fixed angle side-scroller with depth
        // View depth using Z axis (player.z)
        glm::vec3 desired = target_ + glm::vec3(0.0f, 12.0f, 15.0f);
        const float t = std::clamp(followSmooth_ * dt, 0.0f, 1.0f);
        position_ = glm::mix(position_, desired, t);
    }
}

void Camera::processMouse(float xOffset, float yOffset) {
    if (mode_ == ViewMode::PERSPECTIVE_3D) {
        yaw_ += xOffset * mouseSensitivity_;
        pitch_ += yOffset * mouseSensitivity_;
        pitch_ = std::clamp(pitch_, -20.0f, 80.0f);
    }
}

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(position_, target_, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::getProjectionMatrix(float aspectRatio) const {
    if (mode_ == ViewMode::ORTHO_25D) {
        float halfW = orthoSize_ * aspectRatio;
        float halfH = orthoSize_;
        return glm::ortho(-halfW, halfW, -halfH, halfH, 0.1f, 100.0f);
    } else {
        return glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
    }
}
