/**
 * @file ParallaxSystem.cpp
 * @brief Implementation of multi-layered parallax background rendering.
 */

#include "ParallaxSystem.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

/** @brief Initializes the parallax system with far and near texture handles. */
void ParallaxSystem::init(GLuint farTexture, GLuint nearTexture) {
    farTex_ = farTexture;
    nearTex_ = nearTexture;
}

/** @brief Sets the primary static background texture. */
void ParallaxSystem::initBackground(GLuint bgTexture) {
    bgTex_ = bgTexture;
}

/**
 * @brief Renders the parallax layers based on camera position.
 * 
 * @param batcher Reference to the sprite batcher.
 * @param camPos Current camera position.
 */
void ParallaxSystem::draw(SpriteBatcher& batcher, const math::Vec3& camPos) {
    float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float fullUV[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    
    // =========================================================================
    // LAYER 1: FULL-SCREEN BACKGROUND TEXTURE
    // Uses Mode 3 - direct texture, no chroma-keying, no UV math
    // The background_final.png is a purpose-built 1280x720 pixel art scene
    // that exactly matches the reference image composition.
    // No parallax on background - background stays static while clouds move only
    // =========================================================================
    batcher.setMode(3); // Background texture mode (no chroma-key)
    
    // The background quad is large enough to always fill the screen.
    // Background is static (no parallax) - only clouds move
    float bgX = 0.0f;
    batcher.draw(bgTex_, math::Vec3(bgX, 0.0f, -20.0f), math::Vec2(50.0f, 30.0f), 0.0f, color, fullUV);
    
    // =========================================================================
    // LAYER 2: ANIMATED CLOUD OVERLAY (GLSL Skill - Mode 2)
    // Peach/cream semi-transparent cloud sprites from the mountain asset sheet
    // They drift slowly across the background using sin/cos offsets per frame.
    // =========================================================================
    batcher.setMode(2); // Animated cloud mode (with wispiness shader)
    float cloudColor[4] = {1.0f, 0.95f, 0.85f, 0.75f}; // Slightly warm, semi-transparent

    // Cloud UV from the mountain_elements sheet - upper-right region
    float cloudUV[4] = {0.5f, 0.6f, 0.5f, 0.4f};
    
    float t = (float)glutGet(GLUT_ELAPSED_TIME) * 0.001f;
    
    // Slow leftward drift at parallax depth -14
    float cloud1X = camPos.x * 0.5f - 10.0f + sin(t * 0.08f) * 3.0f;
    batcher.draw(farTex_, math::Vec3(cloud1X, 7.0f, -14.0f), math::Vec2(12.0f, 5.0f), 0.0f, cloudColor, cloudUV);
    
    float cloud2X = camPos.x * 0.45f + 18.0f + cos(t * 0.12f) * 2.5f;
    batcher.draw(farTex_, math::Vec3(cloud2X, 6.0f, -13.0f), math::Vec2(9.0f, 4.0f), 0.0f, cloudColor, cloudUV);
    
    float cloud3X = camPos.x * 0.4f - 25.0f + t * 0.3f; // Slow continuous rightward drift
    batcher.draw(farTex_, math::Vec3(cloud3X, 8.0f, -15.0f), math::Vec2(14.0f, 6.0f), 0.0f, cloudColor, cloudUV);
}
