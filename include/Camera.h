#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    Camera();

    void update(float dt, const glm::vec3& playerPos);
    void processMouse(float xOffset, float yOffset);

    glm::mat4 getViewMatrix() const;
    glm::vec3 getPosition() const { return position_; }

private:
    glm::vec3 position_{0.0f, 5.0f, 10.0f};
    glm::vec3 target_{0.0f, 0.0f, 0.0f};
    glm::vec3 offset_{0.0f, 5.0f, 10.0f};

    float yaw_ = -90.0f;
    float pitch_ = 15.0f;
    float followSmooth_ = 6.0f;
    float mouseSensitivity_ = 0.12f;
};
