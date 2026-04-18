#pragma once

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <string>
#include <vector>

#include "SpriteBatcher.h"
#include "Localization.h"
#include "CustomMath.h"

// Separated UI Components for precision animation
struct HeartComponent {
    math::Vec4 uv = {0.0f, 0.0f, 0.11f, 0.11f};
    float scale = 1.0f;
    float shakeOffset = 0.0f;
};

struct CoinComponent {
    math::Vec4 uv = {0.0f, 1.0f - 0.23f, 0.11f, 0.11f};
    int currentFrame = 0;
};

struct ArmorComponent {
    math::Vec4 uvHelmet = {0.0f, 1.0f - 0.35f, 0.11f, 0.11f};
    math::Vec4 uvChest = {0.12f, 1.0f - 0.35f, 0.11f, 0.11f};
    math::Vec4 uvBoots = {0.24f, 1.0f - 0.35f, 0.11f, 0.11f};
};

#include "ECS.h"
#include "Components.h"

class HUD {
public:
    void init(GLuint uiAtlas);
    void draw(SpriteBatcher& batcher, int health, int coins, float gameTime);
    void drawString(SpriteBatcher& batcher, float x, float y, const std::string& text, float scale);
    
    // New unified render and interaction logic
    void render(ECSCoordinator& ecs, Entity player, Entity enemy, int round, bool gameOver, bool isRoundTransition);
    int handleMouse(int button, int state, int x, int y, ECSCoordinator& ecs, Entity player, bool gameOver, bool isRoundTransition);

private:
    void drawPanel(SpriteBatcher& batcher, float x, float y, float w, float h);
    void drawHearts(SpriteBatcher& batcher, int health, float time);
    void drawCoins(SpriteBatcher& batcher, int coins, float time);
    void drawArmor(SpriteBatcher& batcher);

    GLuint atlas_ = 0;
    
    // Precision UV Constants (100% Accurrate to generated atlas)
    const math::Vec4 uvHeartFull = {0.0f, 0.0f, 0.11f, 0.11f};
    const math::Vec4 uvHeartEmpty = {0.33f, 1.0f - 0.11f, 0.11f, 0.11f}; // Corrected Y for GL coordinates
    const math::Vec4 uvCoin = {0.0f, 1.0f - 0.23f, 0.11f, 0.11f};
    const math::Vec4 uvCharA = {0.0f, 1.0f - 0.42f, 0.04f, 0.06f};
    const math::Vec4 uvBorderTL = {0.0f, 0.0f, 0.4f, 0.2f}; // Simplified border
};
