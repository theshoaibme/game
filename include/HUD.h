/**
 * @file HUD.h
 * @brief Defines the HUD class for rendering 2D user interface elements.
 */

#pragma once

#ifdef __APPLE__
#include <GLUT/glut.h>
#endif
#include <string>
#include <vector>

#include "SpriteBatcher.h"
#include "Localization.h"
#include "CustomMath.h"

/**
 * @struct HeartComponent
 * @brief UI component representing a health heart.
 */
struct HeartComponent {
    math::Vec4 uv = {0.0f, 0.0f, 0.11f, 0.11f}; /**< Texture coordinates. */
    float scale = 1.0f;                       /**< Visual scale. */
    float shakeOffset = 0.0f;                 /**< Offset for shaking animation. */
};

/**
 * @struct CoinComponent
 * @brief UI component representing a coin icon.
 */
struct CoinComponent {
    math::Vec4 uv = {0.0f, 1.0f - 0.23f, 0.11f, 0.11f}; /**< Texture coordinates. */
    int currentFrame = 0;                             /**< Animation frame index. */
};

/**
 * @struct ArmorComponent
 * @brief UI component representing armor equipment icons.
 */
struct ArmorComponent {
    math::Vec4 uvHelmet = {0.0f, 1.0f - 0.35f, 0.11f, 0.11f}; /**< Texture for helmet. */
    math::Vec4 uvChest = {0.12f, 1.0f - 0.35f, 0.11f, 0.11f}; /**< Texture for chestpiece. */
    math::Vec4 uvBoots = {0.24f, 1.0f - 0.35f, 0.11f, 0.11f};  /**< Texture for boots. */
};

#include "ECS.h"
#include "Components.h"
#include "GameState.h"

/**
 * @class HUD
 * @brief Manages the rendering and logic of the 2D heads-up display and menus.
 */
class HUD {
public:
    /** @brief Initializes the HUD with a texture atlas. */
    void init(GLuint uiAtlas);
    /** @brief Legacy draw method for basic stats. */
    void draw(SpriteBatcher& batcher, int health, int coins, float gameTime);
    /** @brief Renders a text string using the internal font map. */
    void drawString(SpriteBatcher& batcher, float x, float y, const std::string& text, float scale);
    
    /**
     * @brief Main render entry point for the HUD.
     * @param ecs Reference to the ECS coordinator.
     * @param player Entity ID of the player.
     * @param enemy Entity ID of the enemy.
     * @param round Current round number.
     * @param state Current game state.
     */
    void render(ECSCoordinator& ecs, Entity player, Entity enemy, int round, GameState state);

    /**
     * @brief Processes mouse input for UI interaction.
     * @return Action code representing the user's interaction.
     */
    int handleMouse(int button, int state, int x, int y, int windowWidth, int windowHeight, ECSCoordinator& ecs, Entity player, GameState gameState);

    /**
     * @struct CombatText
     * @brief Floating text that appears in the world (e.g., damage numbers).
     */
    struct CombatText {
        math::Vec3 worldPos; /**< World position. */
        std::string text;    /**< Text content. */
        math::Vec4 color;   /**< RGBA color. */
        float life = 1.0f;   /**< Remaining lifetime in seconds. */
        float velocityY = 2.0f; /**< Vertical float speed. */
    };

    /** @brief Spawns a new floating combat text. */
    void spawnCombatText(const math::Vec3& worldPos, const std::string& text, const math::Vec4& color);
    /** @brief Updates internal HUD logic and combat texts. */
    void update(float dt);
    /** @brief Renders all active floating combat texts. */
    void drawCombatTexts(SpriteBatcher& batcher, const math::Mat4& viewProj);

private:
    /** @brief Internal helper to draw a UI panel/box. */
    void drawPanel(SpriteBatcher& batcher, float x, float y, float w, float h);
    /** @brief Internal helper to render the health bar. */
    void drawHearts(SpriteBatcher& batcher, int health, float time);
    /** @brief Internal helper to render the coin counter. */
    void drawCoins(SpriteBatcher& batcher, int coins, float time);
    /** @brief Internal helper to render armor icons. */
    void drawArmor(SpriteBatcher& batcher);

    GLuint atlas_ = 0; /**< OpenGL texture ID for the UI atlas. */
    std::vector<CombatText> combatTexts_; /**< List of active floating texts. */
    
    // Precision UV Constants (100% Accurrate to generated atlas)
    const math::Vec4 uvHeartFull = {0.0f, 0.0f, 0.11f, 0.11f};
    const math::Vec4 uvHeartEmpty = {0.33f, 1.0f - 0.11f, 0.11f, 0.11f}; 
    const math::Vec4 uvCoin = {0.0f, 1.0f - 0.23f, 0.11f, 0.11f};
    const math::Vec4 uvCharA = {0.0f, 1.0f - 0.42f, 0.04f, 0.06f};
    const math::Vec4 uvBorderTL = {0.0f, 0.0f, 0.4f, 0.2f}; 
};
