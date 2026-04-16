#include "StageRenderer.h"

void StageRenderer::init(GLuint stageTexture) {
    stageTex_ = stageTexture;
}

void StageRenderer::draw(SpriteBatcher& batcher) {
    float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};

    // 1. BASE FLOOR (Repeating Stone Blocks)
    float brickUV[4] = {0.0f, 0.5f, 0.5f, 0.5f};
    for (float x = -15.0f; x <= 15.0f; x += 3.0f) {
        batcher.draw(stageTex_, math::Vec3(x, -2.5f, 0.0f), math::Vec2(3.0f, 3.0f), 0.0f, color, brickUV);
    }

    // 2. CENTRAL LOWER BUILDING (Recessed area for Runic Stone)
    // Left Pillar
    batcher.draw(stageTex_, math::Vec3(-6.0f, -1.0f, 0.0f), math::Vec2(2.0f, 6.0f), 0.0f, color, brickUV);
    // Right Pillar
    batcher.draw(stageTex_, math::Vec3(6.0f, -1.0f, 0.0f), math::Vec2(2.0f, 6.0f), 0.0f, color, brickUV);
    // Ceiling
    batcher.draw(stageTex_, math::Vec3(0.0f, 2.0f, 0.0f), math::Vec2(14.0f, 1.5f), 0.0f, color, brickUV);

    // 3. ELEVATED PLATFORMS
    // Left High Platform
    batcher.draw(stageTex_, math::Vec3(-8.0f, 4.0f, 1.0f), math::Vec2(8.0f, 1.0f), 0.0f, color, brickUV);
    // Right High Platform (Citadel Balcony)
    batcher.draw(stageTex_, math::Vec3(8.0f, 6.0f, 1.0f), math::Vec2(6.0f, 1.0f), 0.0f, color, brickUV);

    // 4. LADDERS
    float ladderUV[4] = {0.0f, 0.0f, 0.12f, 0.5f};
    // To left platform
    batcher.draw(stageTex_, math::Vec3(-4.5f, 1.0f, 0.5f), math::Vec2(1.0f, 4.0f), 0.0f, color, ladderUV);
    // To right balcony
    batcher.draw(stageTex_, math::Vec3(5.0f, 4.0f, 0.5f), math::Vec2(1.0f, 6.0f), 0.0f, color, ladderUV);

    // 5. RUNIC STONE PEDESTAL (The Centerpiece from image copy 3)
    float runicUV[4] = {0.62f, 0.12f, 0.25f, 0.25f};
    batcher.draw(stageTex_, math::Vec3(0.0f, -1.5f, 0.2f), math::Vec2(2.5f, 2.5f), 0.0f, color, runicUV);

    // 6. ARCHED DOORWAY
    float archUV[4] = {0.5f, 0.0f, 0.15f, 0.25f};
    batcher.draw(stageTex_, math::Vec3(-10.0f, -1.5f, 0.1f), math::Vec2(3.0f, 4.0f), 0.0f, color, archUV);
}
