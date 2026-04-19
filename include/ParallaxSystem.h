/**
 * @file ParallaxSystem.h
 * @brief Defines the ParallaxSystem class for background depth effects.
 */

#pragma once

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <vector>
#include "SpriteBatcher.h"
#include "CustomMath.h"

/**
 * @class ParallaxSystem
 * @brief Manages multi-layered background rendering with movement-based offset.
 */
class ParallaxSystem {
public:
    /** @brief Initializes parallax layers with specific textures. */
    void init(GLuint farTexture, GLuint nearTexture);
    /** @brief Initializes a single full-scene background texture. */
    void initBackground(GLuint bgTexture);
    /** @brief Draws the parallax layers based on camera position. */
    void draw(SpriteBatcher& batcher, const math::Vec3& camPos);

private:
    GLuint farTex_ = 0;  /**< OpenGL texture ID for the distant layer. */
    GLuint nearTex_ = 0; /**< OpenGL texture ID for the near layer. */
    GLuint bgTex_ = 0;   /**< OpenGL texture ID for the full background scene. */
};
