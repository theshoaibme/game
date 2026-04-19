/**
 * @file StageRenderer.cpp
 * @brief Implementation of the renderer for fixed stage elements.
 */

#include "StageRenderer.h"

/** @brief Initializes the renderer with a stage texture atlas. */
void StageRenderer::init(GLuint stageTexture) {
    stageTex_ = stageTexture;
}

/**
 * @brief Renders ground tiles and background pillars.
 */
void StageRenderer::draw(SpriteBatcher& batcher) {
    if (stageTex_ == 0) return;

    float tileSize = 1.0f;
    float yGround = -2.0f;
    float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float uvRect[4] = {0.0f, 0.0f, 0.25f, 0.25f}; // Example UV for a tile

    // Draw a ground row
    for (int i = -15; i <= 15; ++i) {
        // Tiles are at Z = 0 as per RenderLayer::Tiles
        math::Vec3 pos(i * tileSize, yGround, 0.0f);
        batcher.draw(stageTex_, pos, math::Vec2(tileSize, tileSize), 0.0f, color, uvRect);
        
        // Draw one layer below
        math::Vec3 posBelow(i * tileSize, yGround - tileSize, 0.0f);
        float uvBelow[4] = {0.0f, 0.25f, 0.25f, 0.25f};
        batcher.draw(stageTex_, posBelow, math::Vec2(tileSize, tileSize), 0.0f, color, uvBelow);
    }

    // Draw some pillars in the background (Z = -5)
    float uvPillar[4] = {0.5f, 0.0f, 0.25f, 0.5f};
    for (int i = -2; i <= 2; ++i) {
        math::Vec3 pillarPos(i * 8.0f, yGround + 2.0f, -5.0f);
        batcher.draw(stageTex_, pillarPos, math::Vec2(2.0f, 5.0f), 0.0f, color, uvPillar);
    }
}
