#include "../include/Camera.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

Camera::Camera(math::Vec3 position) 
    : position_(position), target_({0.0f, 0.0f, 0.0f}), up_({0.0f, 1.0f, 0.0f}) {}

void Camera::update(float /*dt*/) {
    // Basic update logic
}

math::Mat4 Camera::getViewMatrix() const {
    // In legacy GL/GLUT, view is handled by gluLookAt in Game.cpp
    return math::Mat4::identity();
}

math::Mat4 Camera::getProjectionMatrix(float /*aspectRatio*/) const {
    // In legacy GL/GLUT, projection is handled by gluPerspective in Game.cpp
    return math::Mat4::identity();
}
