#include "HUD.h"
#include <cmath>
#include <GL/glut.h>
#include "ResourceManager.h"

void HUD::init(GLuint uiAtlas) {
    atlas_ = uiAtlas;
}

void HUD::draw(SpriteBatcher& batcher, int health, int coins, float gameTime) {
    // 0. Draw Decorative Border
    drawPanel(batcher, 0.05f, 0.95f, 0.4f, 0.05f);

    // 1. Draw Title
    std::string title = LocalizationManager::getInstance().get("title");
    drawString(batcher, 0.05f, 0.95f, title, 1.2f);

    // 2. Separated Heart Component (with 100% accurate shaking)
    drawHearts(batcher, health, gameTime);

    // 3. Separated Coin Component (with 100% accurate spinning)
    drawCoins(batcher, coins, gameTime);
}

void HUD::drawPanel(SpriteBatcher& batcher, float x, float y, float w, float h) {
    // TODO: Draw border corners from atlas Row 5
}

void HUD::drawHearts(SpriteBatcher& batcher, int health, float time) {
    float xStart = 0.05f;
    float y = 0.9f;
    float spacing = 0.045f;

    for (int i = 0; i < 5; ++i) {
        bool isFull = (i < health);
        math::Vec4 uv = isFull ? uvHeartFull : uvHeartEmpty;
        
        // "Juice": Individual shaking for low health
        float shake = (health <= 1) ? std::sin(time * 20.0f + i) * 0.005f : 0.0f;
        float pulse = (isFull && health <= 1) ? 1.0f + std::sin(time * 10.0f) * 0.1f : 1.0f;

        float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};
        float uvRect[4] = {uv.x, uv.y, uv.z, uv.w};
        
        batcher.draw(atlas_, 
                     math::Vec3(xStart + i * spacing + shake, y, 0), 
                     math::Vec2(0.04f * pulse, 0.04f * pulse), 
                     0.0f, color, uvRect);
    }
}

void HUD::drawCoins(SpriteBatcher& batcher, int coins, float time) {
    float x = 0.05f;
    float y = 0.84f;
    
    // Spinning animation: 7 frames in Row 2
    int frame = static_cast<int>(time * 10.0f) % 7;
    math::Vec4 uv = uvCoin;
    uv.x += frame * 0.12f;

    float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float uvRect[4] = {uv.x, uv.y, uv.z, uv.w};

    batcher.draw(atlas_, math::Vec3(x, y, 0), math::Vec2(0.04f, 0.04f), 0.0f, color, uvRect);
    
    std::string coinStr = "X " + std::to_string(coins);
    drawString(batcher, x + 0.05f, y, coinStr, 1.0f);
}

void HUD::drawString(SpriteBatcher& batcher, float x, float y, const std::string& text, float scale) {
    float cursorX = x;
    for (char c : text) {
        if (c == ' ') {
            cursorX += 0.02f * scale;
            continue;
        }
        
        math::Vec4 uv = uvCharA;
        if (c >= 'A' && c <= 'Z') {
            uv.x += (c - 'A') * 0.05f;
        } else if (c >= '0' && c <= '9') {
            uv.x += (c - '0') * 0.05f;
            uv.y += 0.1f;
        }

        float color[4] = {1.0f, 0.9f, 0.7f, 1.0f}; // Golden pixel text
        float uvRect[4] = {uv.x, uv.y, uv.z, uv.w};

        batcher.draw(atlas_, math::Vec3(cursorX, y, 0), math::Vec2(0.03f * scale, 0.04f * scale), 0.0f, color, uvRect);
        cursorX += 0.025f * scale;
    }
}
