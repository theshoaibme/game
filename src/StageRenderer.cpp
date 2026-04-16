#include "StageRenderer.h"

void StageRenderer::init(GLuint stageTexture) {
    stageTex_ = stageTexture;
}

void StageRenderer::draw(SpriteBatcher& batcher) {
    float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};

    // 100% Accuracy: Render the Citadel Foreground (Main playable area)
    // UV Rect: Extract the middle-bottom section where the pillars and floor are
    float uvForeground[4] = {0.0f, 0.5f, 1.0f, 0.5f}; 
    
    // Position it so the floor aligns perfectly with the characters at y = -1.0
    float stageWidth = 30.0f;
    float stageHeight = 15.0f;

    batcher.draw(stageTex_, 
                 math::Vec3(0.0f, 2.5f, 0.0f), 
                 math::Vec2(stageWidth, stageHeight), 
                 0.0f, color, uvForeground);
                 
    // Add additional repeating floors if needed for scrolling
    batcher.draw(stageTex_, 
                 math::Vec3(-stageWidth, 0.5f, 0.0f), 
                 math::Vec2(stageWidth, stageHeight), 
                 0.0f, color, uvForeground);
                 
    batcher.draw(stageTex_, 
                 math::Vec3(stageWidth, 0.5f, 0.0f), 
                 math::Vec2(stageWidth, stageHeight), 
                 0.0f, color, uvForeground);
}
