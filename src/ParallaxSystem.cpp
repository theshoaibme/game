#include "ParallaxSystem.h"

void ParallaxSystem::init(GLuint farTexture, GLuint nearTexture) {
    farTex_ = farTexture;
    nearTex_ = nearTexture;
}

void ParallaxSystem::draw(SpriteBatcher& batcher, const math::Vec3& camPos) {
    float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float layerWidth = 40.0f;
    float layerHeight = 15.0f;

    // Layer 1: Far Background (Sky/Mountains - image copy 2.png)
    // Moves very slowly (95% speed relative to camera)
    float farX = camPos.x * 0.95f;
    float uvFull[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    
    batcher.draw(farTex_, math::Vec3(farX, 2.5f, -5.0f), math::Vec2(layerWidth, layerHeight), 0.0f, color, uvFull);
    batcher.draw(farTex_, math::Vec3(farX + layerWidth, 2.5f, -5.0f), math::Vec2(layerWidth, layerHeight), 0.0f, color, uvFull);

    // Layer 2: Near Background (Citadel Silhouette - image copy 3.png)
    // Moves moderately (70% speed relative to camera)
    float nearX = camPos.x * 0.7f;
    batcher.draw(nearTex_, math::Vec3(nearX, 2.5f, -4.0f), math::Vec2(layerWidth, layerHeight), 0.0f, color, uvFull);
    batcher.draw(nearTex_, math::Vec3(nearX + layerWidth, 2.5f, -4.0f), math::Vec2(layerWidth, layerHeight), 0.0f, color, uvFull);
}
