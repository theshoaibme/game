/**
 * @file HUD.cpp
 * @brief Implementation of the Heads-Up Display rendering logic.
 */

#include "../include/HUD.h"
#include <cmath>
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include "ResourceManager.h"

/** @brief Initializes the HUD with the given UI atlas texture. */
void HUD::init(GLuint uiAtlas) {
    atlas_ = uiAtlas;
}

/** @brief Primary draw call for standard gameplay HUD elements. */
void HUD::draw(SpriteBatcher& batcher, int health, int coins, float gameTime) {
    // 1. Draw Title (PIXEL PEAK DESCENT) - Top Left
    std::string title = LocalizationManager::getInstance().get("title");
    drawString(batcher, 0.02f, 0.96f, title, 1.0f);

    // 2. Separated Heart Component (with 100% accurate shaking)
    drawHearts(batcher, health, gameTime);

    // 3. Separated Coin Component (with 100% accurate spinning)
    drawCoins(batcher, coins, gameTime);

    // 4. Separated Armor Component (Equipment Slots)
    drawArmor(batcher);
}

/** @brief Draws the player's equipped armor slots. */
void HUD::drawArmor(SpriteBatcher& batcher) {
    float x = 0.9f;
    float yStart = 0.9f;
    float spacing = 0.08f;
    
    ArmorComponent armor;
    float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};

    // Helmet
    float uvH[4] = {armor.uvHelmet.x, armor.uvHelmet.y, armor.uvHelmet.z, armor.uvHelmet.w};
    batcher.draw(atlas_, math::Vec3(x, yStart, 0), math::Vec2(0.06f, 0.06f), 0.0f, color, uvH);

    // Chest
    float uvC[4] = {armor.uvChest.x, armor.uvChest.y, armor.uvChest.z, armor.uvChest.w};
    batcher.draw(atlas_, math::Vec3(x, yStart - spacing, 0), math::Vec2(0.06f, 0.06f), 0.0f, color, uvC);

    // Boots
    float uvB[4] = {armor.uvBoots.x, armor.uvBoots.y, armor.uvBoots.z, armor.uvBoots.w};
    batcher.draw(atlas_, math::Vec3(x, yStart - 2 * spacing, 0), math::Vec2(0.06f, 0.06f), 0.0f, color, uvB);
}

/** @brief [Placeholder] Draws a stylized UI panel background. */
void HUD::drawPanel(SpriteBatcher& /*batcher*/, float /*x*/, float /*y*/, float /*w*/, float /*h*/) {
    // TODO: Draw border corners from atlas Row 5
}

/** @brief Draws heart icons representing player health. */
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

/** @brief Draws coin counter and animated coin icon. */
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

/** @brief Renders a string using the pixel font from the UI atlas. */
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
        } else {
            // Unknown character — skip to avoid rendering garbage atlas tile
            cursorX += 0.025f * scale;
            continue;
        }

        float color[4] = {1.0f, 0.9f, 0.7f, 1.0f}; // Golden pixel text
        float uvRect[4] = {uv.x, uv.y, uv.z, uv.w};

        batcher.draw(atlas_, math::Vec3(cursorX, y, 0), math::Vec2(0.03f * scale, 0.04f * scale), 0.0f, color, uvRect);
        cursorX += 0.025f * scale;
    }
}

/** @brief Spawns a new floating text element at a world position. */
void HUD::spawnCombatText(const math::Vec3& worldPos, const std::string& text, const math::Vec4& color) {
    combatTexts_.push_back({worldPos, text, color, 1.0f, 2.5f});
}

/** @brief Updates the lifecycle and movement of combat text elements. */
void HUD::update(float dt) {
    for (auto it = combatTexts_.begin(); it != combatTexts_.end(); ) {
        it->life -= dt;
        it->worldPos.y += it->velocityY * dt;
        it->velocityY *= 0.95f; // Decelerate rise
        if (it->life <= 0) {
            it = combatTexts_.erase(it);
        } else {
            ++it;
        }
    }
}

/** @brief Draws floating combat texts projected from world space to screen space. */
void HUD::drawCombatTexts(SpriteBatcher& batcher, const math::Mat4& viewProj) {
    for (const auto& ct : combatTexts_) {
        // Simple projection: world to screen-ish HUD space
        math::Vec4 clipPos = viewProj * math::Vec4(ct.worldPos.x, ct.worldPos.y, ct.worldPos.z, 1.0f);
        if (clipPos.w <= 0.0f) continue;
        
        float ndcX = clipPos.x / clipPos.w;
        float ndcY = clipPos.y / clipPos.w;
        
        float hudX = (ndcX + 1.0f) * 0.5f;
        float hudY = (ndcY + 1.0f) * 0.5f;

        // Draw with fading alpha and slight scaling pulse
        float scale = 1.0f + (1.0f - ct.life) * 0.5f;
        drawString(batcher, hudX, hudY, ct.text, scale);
    }
}

/** @brief Main HUD render call. Handles both standard HUD and menu overlays. */
void HUD::render(ECSCoordinator& ecs, Entity player, Entity enemy, int round, GameState state) {
    bool playerAlive = ecs.hasComponent<HealthComponent>(player) && ecs.getComponent<HealthComponent>(player).isAlive;
    bool enemyAlive = ecs.hasComponent<HealthComponent>(enemy) && ecs.getComponent<HealthComponent>(enemy).isAlive;

    glUseProgram(0);
    glDisable(GL_DEPTH_TEST);
    // --- START MENU / GAME OVER / ROUND OVER OVERLAY ---
    if (state != GameState::Playing) {
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        glOrtho(0, 1280, 0, 720, -1, 1);
        
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        // Dark Overlay (Full Screen)
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
        glBegin(GL_QUADS);
            glVertex2i(0, 0); glVertex2i(1280, 0);
            glVertex2i(1280, 720); glVertex2i(0, 720);
        glEnd();

        // Background Box (Perfectly Centered: 1280x720 space)
        // Box Width: 480 (400 to 880), Box Height: 350 (185 to 535)
        glColor3f(0.15f, 0.15f, 0.2f);
        glBegin(GL_QUADS);
            glVertex2i(400, 185); glVertex2i(880, 185);
            glVertex2i(880, 535); glVertex2i(400, 535);
        glEnd();
        
        // Border
        glColor3f(0.8f, 0.8f, 0.9f);
        glLineWidth(3.0f);
        glBegin(GL_LINE_LOOP);
            glVertex2i(400, 185); glVertex2i(880, 185);
            glVertex2i(880, 535); glVertex2i(400, 535);
        glEnd();
        glLineWidth(1.0f);

        // Title Message
        glColor3f(1.0f, 1.0f, 1.0f);
        std::string msg = "";
        
        if (state == GameState::StartMenu) {
            std::string shadow = "SHADOW";
            std::string strike = " STRIKE";
            
            // Centering calculation (Times Roman 24)
            int totalWidth = (shadow.length() + strike.length()) * 16;
            int startX = 640 - (totalWidth / 2);

            // 1. Draw "SHADOW" in Blue (Y moved up to match centered box)
            glColor3f(0.2f, 0.4f, 1.0f); 
            glRasterPos2i(startX, 445);
            for (char c : shadow) glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
            
            // 2. Draw " STRIKE" in Red
            glColor3f(1.0f, 0.2f, 0.2f); 
            for (char c : strike) glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);

            // START GAME BUTTON (Moved up to 235-295)
            glColor3f(0.1f, 0.6f, 0.8f);
            glBegin(GL_QUADS);
                glVertex2i(540, 235); glVertex2i(740, 235);
                glVertex2i(740, 295); glVertex2i(540, 295);
            glEnd();
            
            glColor3f(1.0f, 1.0f, 1.0f);
            std::string btnText = "START GAME";
            glRasterPos2i(580, 257);
            for (char c : btnText) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
        } else if (state == GameState::GameOver) {
            msg = playerAlive ? "VICTORY! ALL ROUNDS COMPLETE" : "DEFEAT! BETTER LUCK NEXT TIME";
            std::string rating = playerAlive ? "RATING: S++" : "RATING: F";
            glRasterPos2i(640 - (rating.length() * 5), 355);
            for (char c : rating) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

            // REPLAY BUTTON
            glColor3f(0.8f, 0.5f, 0.1f);
            glBegin(GL_QUADS);
                glVertex2i(430, 235); glVertex2i(630, 235);
                glVertex2i(630, 285); glVertex2i(430, 285);
            glEnd();
            glColor3f(1.0f, 1.0f, 1.0f);
            std::string rText = "REPLAY";
            glRasterPos2i(495, 253);
            for (char c : rText) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

            // PLAY AGAIN/RESTART BUTTON
            glColor3f(0.1f, 0.7f, 0.1f);
            glBegin(GL_QUADS);
                glVertex2i(650, 235); glVertex2i(850, 235);
                glVertex2i(850, 285); glVertex2i(650, 285);
            glEnd();
            glColor3f(1.0f, 1.0f, 1.0f);
            std::string bText = "RESTART GAME";
            glRasterPos2i(700, 253);
            for (char c : bText) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

            glRasterPos2i(640 - (msg.length() * 7), 445);
            for (char c : msg) glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);

        } else if (state == GameState::RoundOver) {
            msg = "ROUND " + std::to_string(round) + " COMPLETE";
            
            // REPLAY ROUND BUTTON
            glColor3f(0.8f, 0.5f, 0.1f);
            glBegin(GL_QUADS);
                glVertex2i(430, 235); glVertex2i(630, 235);
                glVertex2i(630, 285); glVertex2i(430, 285);
            glEnd();
            glColor3f(1.0f, 1.0f, 1.0f);
            std::string replayText = "REPLAY ROUND";
            glRasterPos2i(470, 253);
            for (char c : replayText) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

            // NEXT ROUND BUTTON
            glColor3f(0.1f, 0.7f, 0.1f);
            glBegin(GL_QUADS);
                glVertex2i(650, 235); glVertex2i(850, 235);
                glVertex2i(850, 285); glVertex2i(650, 285);
            glEnd();
            glColor3f(1.0f, 1.0f, 1.0f);
            std::string nextText = "NEXT ROUND";
            glRasterPos2i(690, 253);
            for (char c : nextText) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

            glRasterPos2i(640 - (msg.length() * 7), 445);
            for (char c : msg) glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
        }
        
        glPopMatrix();
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glEnable(GL_TEXTURE_2D);
    }

    // Round Indicator (Top Center)
    if (state != GameState::StartMenu && state != GameState::GameOver) {
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        glOrtho(0, 1280, 0, 720, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        glColor3f(1.0f, 1.0f, 1.0f);
        std::string rMsg = "ROUND " + std::to_string(round);
        glRasterPos2i(640 - (rMsg.length() * 4), 680);
        for (char c : rMsg) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
        glPopMatrix();
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
    }

    // --- ATTACK BUTTONS (RIGHT SIDE) ---
    if (playerAlive) {
        glDisable(GL_TEXTURE_2D);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        glOrtho(0, 1280, 0, 720, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        std::string attacks[] = {"KICK", "PUNCH", "KNIFE", "GUN"};
        float iconColors[][3] = {
            {0.6f, 0.3f, 0.1f}, // Boot (Brown)
            {0.9f, 0.7f, 0.5f}, // Fist (Flesh)
            {0.7f, 0.8f, 0.9f}, // Knife (Steel)
            {0.3f, 0.3f, 0.3f}  // Gun (Gray)
        };
        int activeIdx = (int)ecs.getComponent<CombatComponent>(player).activeAttack;

        for (int j = 0; j < 4; ++j) {
            int bx = 1210;
            int by = 670 - (j * 35);

            if (activeIdx == j) glColor3f(0.8f, 0.1f, 0.1f);
            else glColor3f(0.15f, 0.15f, 0.15f);
            
            glBegin(GL_QUADS);
            glVertex2i(bx, by); glVertex2i(bx + 50, by);
            glVertex2i(bx + 50, by + 25); glVertex2i(bx, by + 25);
            glEnd();

            glColor3fv(iconColors[j]);
            glBegin(GL_QUADS);
            glVertex2i(bx + 3, by + 3); glVertex2i(bx + 18, by + 3);
            glVertex2i(bx + 18, by + 22); glVertex2i(bx + 3, by + 22);
            glEnd();

            glColor3f(1.0f, 1.0f, 1.0f);
            std::string labels[] = {"Kick", "Punch", "Knife", "Gun"};
            glRasterPos2i(bx + 21, by + 9);
            for (char c : labels[j]) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, c);
        }

        glPopMatrix();
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glEnable(GL_TEXTURE_2D);
    }

    // --- BOTTOM INSTRUCTIONS ---
    if (playerAlive) {
        glDisable(GL_TEXTURE_2D);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        glOrtho(0, 1280, 0, 720, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        glColor3f(0.8f, 0.8f, 0.8f);
        std::string inst = "WASD: MOVE | SHIFT: RUN | F/J: ATTACK | 1-4: SELECT ATTACK";
        glRasterPos2i(420, 25); 
        for (char c : inst) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

        glPopMatrix();
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glEnable(GL_TEXTURE_2D);
    }
    glEnable(GL_DEPTH_TEST);
}

/** @brief Handles mouse input for UI button interactions. */
int HUD::handleMouse(int button, int state, int x, int y, int windowWidth, int windowHeight, ECSCoordinator& ecs, Entity player, GameState gameState) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        // 1. Calculate Viewport Transform (matches main.cpp reshape)
        float targetAspect = 16.0f / 9.0f;
        float currentAspect = (float)windowWidth / (float)windowHeight;
        float viewW, viewH, viewX, viewY;
        
        if (currentAspect > targetAspect) {
            viewH = (float)windowHeight;
            viewW = viewH * targetAspect;
            viewX = ((float)windowWidth - viewW) / 2.0f;
            viewY = 0.0f;
        } else {
            viewW = (float)windowWidth;
            viewH = viewW / targetAspect;
            viewX = 0.0f;
            viewY = ((float)windowHeight - viewH) / 2.0f;
        }

        // 2. Transform mouse coordinates to 16:9 HUD space (1280x720)
        float relativeX = (float)x - viewX;
        float relativeY = (float)y - viewY;
        
        float scaledX = relativeX * (1280.0f / viewW);
        float scaledY = relativeY * (720.0f / viewH);
        
        int hudY = 720 - (int)scaledY;
        int hudX = (int)scaledX;

        // Start Menu Button
        if (gameState == GameState::StartMenu) {
            if (hudX >= 540 && hudX <= 740 && hudY >= 235 && hudY <= 295) {
                return 5; // Start action
            }
            return 0;
        }

        // Unified Button Hitboxes (Adjusted to new Y: 235-285)
        if (gameState == GameState::GameOver || gameState == GameState::RoundOver) {
            if (hudX >= 430 && hudX <= 630 && hudY >= 235 && hudY <= 285) {
                return 4; 
            }
            if (hudX >= 650 && hudX <= 850 && hudY >= 235 && hudY <= 285) {
                return (gameState == GameState::GameOver) ? 2 : 3;
            }
        }

        auto& combat = ecs.getComponent<CombatComponent>(player);
        if (hudX >= 1210 && hudX <= 1260) {
            if (hudY >= 670 && hudY <= 695) combat.activeAttack = AttackType::Kick;
            else if (hudY >= 635 && hudY <= 660) combat.activeAttack = AttackType::Punch;
            else if (hudY >= 600 && hudY <= 625) combat.activeAttack = AttackType::Knife;
            else if (hudY >= 565 && hudY <= 590) combat.activeAttack = AttackType::Gun;
            return 1;
        }
    }
    return 0;
}
