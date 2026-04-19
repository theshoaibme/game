/**
 * @file Map.cpp
 * @brief Implementation of the Map class for level geometry and themes.
 */

#include "Map.h"

/** @brief Default constructor. Loads the Forest theme. */
Map::Map() {
    load(MapTheme::Forest);
}

/**
 * @brief Loads a specific map theme and reconstructs geometry.
 */
void Map::load(MapTheme theme) {
    theme_ = theme;
    walls_.clear();
    obstacles_.clear();
    zones_.clear();
    respawnPoints_.clear();

    buildBoundaryWalls();

    switch (theme_) {
        case MapTheme::Forest:
            buildForest();
            break;
        case MapTheme::Desert:
            buildDesert();
            break;
        case MapTheme::Ice:
            buildIce();
            break;
        case MapTheme::Industrial:
            buildIndustrial();
            break;
    }

    if (obstacles_.size() > 2) {
        obstacles_.resize(2);
    }

    if (respawnPoints_.size() > 2) {
        respawnPoints_.resize(2);
    }
}

/** @return The current active theme. */
MapTheme Map::getTheme() const { return theme_; }
/** @return List of static wall rects. */
const std::vector<Rect>& Map::getWalls() const { return walls_; }
/** @return List of interactive obstacles. */
const std::vector<Obstacle>& Map::getObstacles() const { return obstacles_; }
/** @return Mutable reference to obstacles. */
std::vector<Obstacle>& Map::getObstaclesMutable() { return obstacles_; }
/** @return List of special zones (safe/trap). */
const std::vector<Zone>& Map::getZones() const { return zones_; }
/** @return List of valid respawn locations. */
const std::vector<Vec2>& Map::getRespawnPoints() const { return respawnPoints_; }

/** @return Total width of the map. */
float Map::getWidth() const { return width_; }
/** @return Total height of the map. */
float Map::getHeight() const { return height_; }

/** @brief [Internal] Constructs the outer boundary walls. */
void Map::buildBoundaryWalls() {
    walls_.push_back(Rect{0.0f, 0.0f, width_, 0.5f});
    walls_.push_back(Rect{0.0f, height_ - 0.5f, width_, 0.5f});
    walls_.push_back(Rect{0.0f, 0.0f, 0.5f, height_});
    walls_.push_back(Rect{width_ - 0.5f, 0.0f, 0.5f, height_});
}

/** @brief [Internal] Populates Forest theme geometry. */
void Map::buildForest() {
    walls_.push_back(Rect{7.0f, 5.0f, 1.0f, 8.0f});
    walls_.push_back(Rect{22.0f, 5.0f, 1.0f, 8.0f});

    obstacles_.push_back(Obstacle{Rect{11.0f, 4.0f, 1.4f, 1.4f}, true, 35.0f, false});
    obstacles_.push_back(Obstacle{Rect{14.0f, 8.0f, 1.4f, 1.4f}, true, 35.0f, false});
    obstacles_.push_back(Obstacle{Rect{17.0f, 12.0f, 1.4f, 1.4f}, true, 35.0f, false});

    zones_.push_back(Zone{Rect{2.0f, 2.0f, 3.0f, 2.0f}, ZoneType::Safe});
    zones_.push_back(Zone{Rect{24.0f, 13.0f, 3.5f, 2.5f}, ZoneType::Trap});

    respawnPoints_.push_back(Vec2(2.0f, 15.0f));
    respawnPoints_.push_back(Vec2(27.0f, 3.0f));
    respawnPoints_.push_back(Vec2(27.0f, 15.0f));
}

/** @brief [Internal] Populates Desert theme geometry. */
void Map::buildDesert() {
    walls_.push_back(Rect{10.0f, 2.0f, 1.0f, 6.0f});
    walls_.push_back(Rect{19.0f, 10.0f, 1.0f, 6.0f});

    obstacles_.push_back(Obstacle{Rect{8.0f, 10.0f, 1.8f, 1.2f}, true, 45.0f, false});
    obstacles_.push_back(Obstacle{Rect{14.0f, 5.0f, 1.8f, 1.2f}, true, 45.0f, false});
    obstacles_.push_back(Obstacle{Rect{21.0f, 7.5f, 1.8f, 1.2f}, true, 45.0f, false});

    zones_.push_back(Zone{Rect{1.5f, 13.0f, 4.0f, 2.0f}, ZoneType::Safe});
    zones_.push_back(Zone{Rect{12.0f, 12.5f, 5.5f, 2.8f}, ZoneType::Trap});

    respawnPoints_.push_back(Vec2(3.0f, 3.0f));
    respawnPoints_.push_back(Vec2(15.0f, 16.0f));
    respawnPoints_.push_back(Vec2(27.0f, 10.0f));
}

/** @brief [Internal] Populates Ice theme geometry. */
void Map::buildIce() {
    walls_.push_back(Rect{5.0f, 8.0f, 6.0f, 1.0f});
    walls_.push_back(Rect{19.0f, 8.0f, 6.0f, 1.0f});

    obstacles_.push_back(Obstacle{Rect{12.0f, 3.0f, 1.5f, 1.5f}, true, 30.0f, false});
    obstacles_.push_back(Obstacle{Rect{15.0f, 13.0f, 1.5f, 1.5f}, true, 30.0f, false});

    zones_.push_back(Zone{Rect{24.0f, 2.0f, 3.0f, 2.0f}, ZoneType::Safe});
    zones_.push_back(Zone{Rect{10.0f, 7.2f, 10.0f, 2.0f}, ZoneType::Trap});

    respawnPoints_.push_back(Vec2(2.0f, 9.0f));
    respawnPoints_.push_back(Vec2(27.0f, 9.0f));
    respawnPoints_.push_back(Vec2(15.0f, 2.0f));
}

/** @brief [Internal] Populates Industrial theme geometry. */
void Map::buildIndustrial() {
    walls_.push_back(Rect{9.0f, 3.0f, 0.8f, 12.0f});
    walls_.push_back(Rect{20.0f, 3.0f, 0.8f, 12.0f});
    walls_.push_back(Rect{12.0f, 8.5f, 6.0f, 0.8f});

    obstacles_.push_back(Obstacle{Rect{5.5f, 4.0f, 1.6f, 1.6f}, true, 50.0f, false});
    obstacles_.push_back(Obstacle{Rect{22.5f, 12.0f, 1.6f, 1.6f}, true, 50.0f, false});
    obstacles_.push_back(Obstacle{Rect{14.2f, 4.0f, 1.6f, 1.6f}, true, 50.0f, false});

    zones_.push_back(Zone{Rect{2.0f, 14.0f, 3.0f, 2.0f}, ZoneType::Safe});
    zones_.push_back(Zone{Rect{24.5f, 2.0f, 3.0f, 2.0f}, ZoneType::Safe});
    zones_.push_back(Zone{Rect{13.0f, 7.5f, 4.0f, 2.0f}, ZoneType::Trap});

    respawnPoints_.push_back(Vec2(2.0f, 2.0f));
    respawnPoints_.push_back(Vec2(28.0f, 16.0f));
    respawnPoints_.push_back(Vec2(15.0f, 16.0f));
}
