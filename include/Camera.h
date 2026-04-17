#pragma once

#include "CustomMath.h"

class Camera {
public:
    Camera(math::Vec3 position = {0.0f, 0.0f, 5.0f});

    void update(float dt);
    
    math::Mat4 getViewMatrix() const;
    math::Mat4 getProjectionMatrix(float aspectRatio) const;
    math::Mat4 getViewProjectionMatrix() const;

    math::Vec3 getPosition() const { return position_; }
    void setPosition(const math::Vec3& pos) { position_ = pos; }

private:
    math::Vec3 position_;
    math::Vec3 target_;
    math::Vec3 up_;

    float fov_ = 45.0f;
    float nearPlane_ = 0.1f;
    float farPlane_ = 100.0f;
};
