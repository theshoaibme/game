#pragma once

#include <cmath>

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    Vec2() = default;
    Vec2(float px, float py) : x(px), y(py) {}

    Vec2 operator+(const Vec2& rhs) const { return Vec2(x + rhs.x, y + rhs.y); }
    Vec2 operator-(const Vec2& rhs) const { return Vec2(x - rhs.x, y - rhs.y); }
    Vec2 operator*(float s) const { return Vec2(x * s, y * s); }
};

inline float length(const Vec2& v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}

inline Vec2 normalize(const Vec2& v) {
    float len = length(v);
    if (len <= 0.0001f) {
        return Vec2(0.0f, 0.0f);
    }
    return Vec2(v.x / len, v.y / len);
}

struct Rect {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;
};

struct Color {
    float r = 1.0f;
    float g = 1.0f;
    float b = 1.0f;
};

enum class CharacterType {
    Ranger,
    Bomber,
    Tank,
    Rogue
};

enum class BombType {
    Normal,
    Cluster,
    Timer,
    Sticky,
    Smoke,
    Flash,
    ClusterMini
};

enum class ZoneType {
    Safe,
    Trap
};

enum class MapTheme {
    Forest,
    Desert,
    Ice,
    Industrial
};

enum class RenderLayer {
    BackgroundFar = -30,
    BackgroundMid = -20,
    BackgroundNear = -10,
    Tiles = 0,
    Character = 5,
    Tools = 10,
    UI = 100
};
