#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    enum class ViewMode {
        PERSPECTIVE_3D,
        ORTHO_25D
    };

    Camera();

    void update(float dt, const glm::vec3& playerPos);
    void processMouse(float xOffset, float yOffset);
    void setViewMode(ViewMode mode) { mode_ = mode; }

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix(float aspectRatio) const;
    glm::vec3 getPosition() const { return position_; }

private:
    ViewMode mode_ = ViewMode::ORTHO_25D;
    glm::vec3 position_{0.0f, 2.0f, 10.0f};
    glm::vec3 target_{0.0f, 0.0f, 0.0f};
    glm::vec3 offset_{0.0f, 2.0f, 10.0f};

    float orthoSize_ = 5.0f;
    float yaw_ = -90.0f;
    float pitch_ = 0.0f;
    float followSmooth_ = 8.0f;
    float mouseSensitivity_ = 0.12f;
};
