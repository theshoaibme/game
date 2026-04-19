/**
 * @file Camera.cpp
 * @brief Implementation of the 3D perspective camera.
 */

#include "../include/Camera.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#endif

/**
 * @brief Constructor.
 * 
 * @param position Initial position of the camera.
 */
Camera::Camera(math::Vec3 position) 
    : position_(position), target_({0.0f, 0.0f, 0.0f}), up_({0.0f, 1.0f, 0.0f}) {}

/** @brief [Placeholder] Updates camera state. */
void Camera::update(float /*dt*/) {
    // Basic update logic
}

/** @return 4x4 View Matrix derived from camera position and target. */
math::Mat4 Camera::getViewMatrix() const {
    return math::Mat4::lookAt(position_, position_ + math::Vec3(0, 0, -1), up_);
}

/** @return 4x4 Perspective Projection Matrix. */
math::Mat4 Camera::getProjectionMatrix(float aspectRatio) const {
    return math::Mat4::perspective(45.0f, aspectRatio, 0.1f, 1000.0f);
}

/** @return Combined View-Projection matrix with default 16:9 aspect ratio. */
math::Mat4 Camera::getViewProjectionMatrix() const {
    // Standard 16:9 aspect ratio if not specified
    return getProjectionMatrix(16.0f / 9.0f) * getViewMatrix();
}
