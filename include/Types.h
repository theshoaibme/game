/**
 * @file Types.h
 * @brief Defines common data structures and enums used across the project.
 */

#pragma once

#include <cmath>

/**
 * @struct Vec2
 * @brief Legacy 2D vector for simpler math operations.
 */
struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    Vec2() = default;
    Vec2(float px, float py) : x(px), y(py) {}

    Vec2 operator+(const Vec2& rhs) const { return Vec2(x + rhs.x, y + rhs.y); }
    Vec2 operator-(const Vec2& rhs) const { return Vec2(x - rhs.x, y - rhs.y); }
    Vec2 operator*(float s) const { return Vec2(x * s, y * s); }
};

/** @return Magnitude of the 2D vector. */
inline float length(const Vec2& v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}

/** @return Unit vector in the same 2D direction. */
inline Vec2 normalize(const Vec2& v) {
    float len = length(v);
    if (len <= 0.0001f) {
        return Vec2(0.0f, 0.0f);
    }
    return Vec2(v.x / len, v.y / len);
}

/**
 * @struct Rect
 * @brief Represents a 2D rectangle for collisions and layout.
 */
struct Rect {
    float x = 0.0f; /**< X-coordinate of the center. */
    float y = 0.0f; /**< Y-coordinate of the center. */
    float w = 0.0f; /**< Width of the rectangle. */
    float h = 0.0f; /**< Height of the rectangle. */
};

/**
 * @struct Color
 * @brief Simple RGB color structure.
 */
struct Color {
    float r = 1.0f; /**< Red component (0.0 to 1.0). */
    float g = 1.0f; /**< Green component (0.0 to 1.0). */
    float b = 1.0f; /**< Blue component (0.0 to 1.0). */
};

/** @enum CharacterType
 * @brief Different classes of playable or NPC characters.
 */
enum class CharacterType {
    Ranger,
    Bomber,
    Tank,
    Rogue
};

/** @enum BombType
 * @brief Categorizes different types of explosives.
 */
enum class BombType {
    Normal,
    Cluster,
    Timer,
    Sticky,
    Smoke,
    Flash,
    ClusterMini
};

/** @enum ZoneType
 * @brief Defines the function of a map region.
 */
enum class ZoneType {
    Safe,
    Trap
};

/** @enum MapTheme
 * @brief Visual and environmental themes for game levels.
 */
enum class MapTheme {
    Forest,
    Desert,
    Ice,
    Industrial
};

/** @enum RenderLayer
 * @brief Z-order layers for consistent depth in rendering.
 */
enum class RenderLayer {
    BackgroundFar = -30,
    BackgroundMid = -20,
    BackgroundNear = -10,
    Tiles = 0,
    Character = 5,
    Tools = 10,
    UI = 100
};
