/**
 * @file SpriteBatcher.h
 * @brief Defines the SpriteBatcher class for efficient 2D sprite rendering.
 */

#pragma once
#define GL_GLEXT_PROTOTYPES 1
#ifdef __APPLE__
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#else
#include <GL/glut.h>
#include <GL/gl.h>
#include <GL/glext.h>
#endif
#include <string>
#include <vector>
#include "CustomMath.h"

/**
 * @class SpriteBatcher
 * @brief Collects and renders 2D sprites in efficient batches.
 */
class SpriteBatcher {
public:
    /** @brief Default constructor. */
    SpriteBatcher() = default;

    /** @brief Initializes OpenGL buffers and shaders for batching. */
    bool init();

    /** @brief Prepares the batcher for a new frame. */
    void begin(const math::Mat4& projectionView);

    /** @brief Submits all queued sprites to the GPU. */
    void end();

    /**
     * @brief Adds a sprite to the current batch.
     * @param texture OpenGL texture ID.
     * @param position 3D position in the world.
     * @param size 2D scale factor.
     * @param rotation Rotation around the Z-axis (degrees).
     * @param color RGBA color multiplier.
     * @param uvRect Texture coordinates {u, v, width, height}.
     * @param flipX true to flip the sprite horizontally.
     */
    void draw(GLuint texture, 
              const math::Vec3& position, 
              const math::Vec2& size, 
              float rotation, 
              const float color[4], 
              const float uvRect[4],
              bool flipX = false);

    /** @brief Sets the rendering mode/technique (e.g., solid color, texture). */
    void setMode(int mode);

    /** @brief Sets the current simulation time for animated shaders. */
    void setTime(float t) { uTime_ = t; }

    /** @brief Explicitly sets the view-projection matrix. */
    void setViewProjection(const math::Mat4& vp) { viewProjMatrix_ = vp; }
    /** @return The current view-projection matrix. */
    math::Mat4 getViewProjection() const { return viewProjMatrix_; }

private:
    math::Mat4 viewProjMatrix_; /**< Current transformation matrix. */
    int uMode_ = 0;             /**< Current shader mode uniform. */
    float uTime_ = 0.0f;        /**< Current time uniform. */
    
    GLuint vao_ = 0; /**< Vertex Array Object for sprite quads. */
    GLuint vbo_ = 0; /**< Vertex Buffer Object for sprite quads. */
};
