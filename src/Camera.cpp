#include "../include/Camera.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#endif

Camera::Camera(math::Vec3 position) 
    : position_(position), target_({0.0f, 0.0f, 0.0f}), up_({0.0f, 1.0f, 0.0f}) {}

void Camera::update(float /*dt*/) {
    // Basic update logic
}

math::Mat4 Camera::getViewMatrix() const {
    return math::Mat4::lookAt(position_, position_ + math::Vec3(0, 0, -1), up_);
}

math::Mat4 Camera::getProjectionMatrix(float aspectRatio) const {
    return math::Mat4::perspective(45.0f, aspectRatio, 0.1f, 1000.0f);
}

math::Mat4 Camera::getViewProjectionMatrix() const {
    // Standard 16:9 aspect ratio if not specified
    return getProjectionMatrix(16.0f / 9.0f) * getViewMatrix();
}
