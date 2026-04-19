/**
 * @file UI.cpp
 * @brief Implementation of legacy fixed-function UI rendering utilities.
 */

#include "UI.h"

#include <GL/glut.h>

#include <iomanip>
#include <sstream>

/** @brief Draws the gameplay HUD using fixed-function OpenGL. */
void UI::drawHUD(const Player& player, int gameTime, const Map& map, BombType selectedBomb) const {
    drawBar(0.8f, 17.1f, 8.0f, 0.6f, player.getHealth() / player.getMaxHealth(),
            Color{0.2f, 0.85f, 0.25f}, Color{0.3f, 0.15f, 0.15f});

    std::ostringstream oss;
    oss << "HP: " << static_cast<int>(player.getHealth()) << "   Score: " << player.getScore()
        << "   Kills: " << player.getKills();
    drawText(0.8f, 16.6f, oss.str());

    std::ostringstream top;
    top << "Map: " << mapName(map.getTheme()) << "   Time: " << gameTime << "s";
    drawText(10.2f, 17.3f, top.str());

    std::ostringstream bombs;
    bombs << "Selected: " << bombName(selectedBomb)
          << " | 1:N(" << player.getBombCount(BombType::Normal)
          << ") 2:C(" << player.getBombCount(BombType::Cluster)
          << ") 3:T(" << player.getBombCount(BombType::Timer)
          << ") 4:S(" << player.getBombCount(BombType::Sticky)
          << ") 5:Sm(" << player.getBombCount(BombType::Smoke)
          << ") 6:F(" << player.getBombCount(BombType::Flash) << ")";
    drawText(0.8f, 0.5f, bombs.str());

    drawText(0.8f, 1.0f, "Move: WASD | Place Bomb: SPACE | Character: 7/8/9/0 | Map: F/D/I/O");
}

/** @brief Draws the Game Over screen overlay. */
void UI::drawGameOver(const Player& player) const {
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(7.0f, 6.0f);
    glVertex2f(23.0f, 6.0f);
    glVertex2f(23.0f, 12.0f);
    glVertex2f(7.0f, 12.0f);
    glEnd();

    glColor3f(1.0f, 0.8f, 0.2f);
    drawText(11.8f, 10.4f, "GAME OVER");

    std::ostringstream score;
    score << "Final Score: " << player.getScore() << "   Kills: " << player.getKills();
    drawText(10.0f, 9.2f, score.str());

    drawText(9.4f, 8.0f, "Press R to restart current map");
}

/** @brief Helper to render a string at a specific raster position. */
void UI::drawText(float x, float y, const std::string& text) const {
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, c);
    }
}

/** @brief Helper to draw a progress/health bar. */
void UI::drawBar(float x, float y, float w, float h, float ratio, const Color& fill, const Color& back) const {
    if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }

    glColor3f(back.r, back.g, back.b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();

    glColor3f(fill.r, fill.g, fill.b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w * ratio, y);
    glVertex2f(x + w * ratio, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

/** @return Human-readable name for a map theme. */
std::string UI::mapName(MapTheme theme) const {
    switch (theme) {
        case MapTheme::Forest:
            return "Forest Arena";
        case MapTheme::Desert:
            return "Desert Arena";
        case MapTheme::Ice:
            return "Ice Map";
        case MapTheme::Industrial:
            return "Industrial Zone";
    }
    return "Unknown";
}

/** @return Human-readable name for a bomb type. */
std::string UI::bombName(BombType type) const {
    switch (type) {
        case BombType::Normal:
            return "Normal";
        case BombType::Cluster:
            return "Cluster";
        case BombType::Timer:
            return "Timer";
        case BombType::Sticky:
            return "Sticky";
        case BombType::Smoke:
            return "Smoke";
        case BombType::Flash:
            return "Flash";
        case BombType::ClusterMini:
            return "Mini";
    }
    return "Unknown";
}
