/**
 * @file Camera.h
 * @brief Defines the Camera class for managing view and projection matrices.
 */

#pragma once

#include "CustomMath.h"

/**
 * @class Camera
 * @brief Represents a virtual camera in 3D space.
 */
class Camera {
public:
    /**
     * @brief Constructor for Camera.
     * @param position Initial position of the camera.
     */
    Camera(math::Vec3 position = {0.0f, 0.0f, 5.0f});

    /**
     * @brief Updates the camera's state.
     * @param dt Delta time since the last frame.
     */
    void update(float dt);
    
    /** @return The 4x4 view matrix. */
    math::Mat4 getViewMatrix() const;
    /** @brief Generates a perspective projection matrix. */
    math::Mat4 getProjectionMatrix(float aspectRatio) const;
    /** @return The combined view-projection matrix. */
    math::Mat4 getViewProjectionMatrix() const;

    /** @return The current camera position. */
    math::Vec3 getPosition() const { return position_; }
    /** @brief Sets the camera's world position. */
    void setPosition(const math::Vec3& pos) { position_ = pos; }

private:
    math::Vec3 position_; /**< Camera position in world space. */
    math::Vec3 target_;   /**< Target point the camera is looking at. */
    math::Vec3 up_;       /**< Up vector for the camera orientation. */

    float fov_ = 45.0f;       /**< Field of view in degrees. */
    float nearPlane_ = 0.1f;  /**< Near clipping plane distance. */
    float farPlane_ = 100.0f; /**< Far clipping plane distance. */
};
