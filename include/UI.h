#pragma once

#include <string>

#include "Map.h"
#include "Player.h"

class UI {
public:
    void drawHUD(const Player& player, int gameTime, const Map& map, BombType selectedBomb) const;
    void drawGameOver(const Player& player) const;

private:
    void drawText(float x, float y, const std::string& text) const;
    void drawBar(float x, float y, float w, float h, float ratio, const Color& fill, const Color& back) const;
    std::string mapName(MapTheme theme) const;
    std::string bombName(BombType type) const;
};
