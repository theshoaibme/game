#pragma once

#include <vector>

#include "Types.h"

struct Obstacle {
    Rect bounds;
    bool breakable = false;
    float health = 40.0f;
    bool destroyed = false;
};

struct Zone {
    Rect bounds;
    ZoneType type = ZoneType::Safe;
};

class Map {
public:
    Map();

    void load(MapTheme theme);

    MapTheme getTheme() const;
    const std::vector<Rect>& getWalls() const;
    const std::vector<Obstacle>& getObstacles() const;
    std::vector<Obstacle>& getObstaclesMutable();
    const std::vector<Zone>& getZones() const;
    const std::vector<Vec2>& getRespawnPoints() const;

    float getWidth() const;
    float getHeight() const;

private:
    void buildBoundaryWalls();
    void buildForest();
    void buildDesert();
    void buildIce();
    void buildIndustrial();

    MapTheme theme_ = MapTheme::Forest;
    float width_ = 30.0f;
    float height_ = 18.0f;

    std::vector<Rect> walls_;
    std::vector<Obstacle> obstacles_;
    std::vector<Zone> zones_;
    std::vector<Vec2> respawnPoints_;
};
