/**
 * @file UI.h
 * @brief Defines the legacy UI class for basic HUD elements.
 */

#pragma once

#include <string>

#include "Map.h"
#include "Player.h"

/**
 * @class UI
 * @brief Legacy system for drawing primitive HUD elements and text.
 */
class UI {
public:
    /** @brief Renders the active gameplay HUD. */
    void drawHUD(const Player& player, int gameTime, const Map& map, BombType selectedBomb) const;
    /** @brief Renders the game over overlay. */
    void drawGameOver(const Player& player) const;

private:
    /** @brief Internal helper for legacy bitmap text rendering. */
    void drawText(float x, float y, const std::string& text) const;
    /** @brief Internal helper for rendering primitive status bars. */
    void drawBar(float x, float y, float w, float h, float ratio, const Color& fill, const Color& back) const;
    /** @brief Returns a localized name for a map theme. */
    std::string mapName(MapTheme theme) const;
    /** @brief Returns a localized name for a bomb type. */
    std::string bombName(BombType type) const;
};
