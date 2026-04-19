/**
 * @file Map.h
 * @brief Defines the Map class and related structures for world data.
 */

#pragma once

#include <vector>
#include "Types.h"

/**
 * @struct Obstacle
 * @brief Represents a physical object in the world that can potentially be destroyed.
 */
struct Obstacle {
    Rect bounds;            /**< AABB bounds of the obstacle. */
    bool breakable = false; /**< true if the obstacle can take damage and be destroyed. */
    float health = 40.0f;   /**< Current health of the obstacle. */
    bool destroyed = false; /**< true if the obstacle has been destroyed. */
};

/**
 * @struct Zone
 * @brief Represents a specific region in the map with a designated type.
 */
struct Zone {
    Rect bounds;                /**< AABB bounds of the zone. */
    ZoneType type = ZoneType::Safe; /**< Functional type of the zone. */
};

/**
 * @class Map
 * @brief Contains all static and dynamic world data for a level.
 */
class Map {
public:
    /** @brief Constructor. */
    Map();

    /** @brief Loads level data based on a theme. */
    void load(MapTheme theme);

    /** @return Current theme of the map. */
    MapTheme getTheme() const;
    /** @return List of static wall boundaries. */
    const std::vector<Rect>& getWalls() const;
    /** @return List of world obstacles. */
    const std::vector<Obstacle>& getObstacles() const;
    /** @return Mutable reference to obstacles. */
    std::vector<Obstacle>& getObstaclesMutable();
    /** @return List of functional zones. */
    const std::vector<Zone>& getZones() const;
    /** @return List of spawn/respawn coordinates. */
    const std::vector<Vec2>& getRespawnPoints() const;

    /** @return Width of the map in world units. */
    float getWidth() const;
    /** @return Height of the map in world units. */
    float getHeight() const;

private:
    void buildBoundaryWalls(); /**< Internal helper to create map borders. */
    void buildForest();        /**< Generates forest theme layout. */
    void buildDesert();        /**< Generates desert theme layout. */
    void buildIce();           /**< Generates ice theme layout. */
    void buildIndustrial();    /**< Generates industrial theme layout. */

    MapTheme theme_ = MapTheme::Forest; /**< Current active theme. */
    float width_ = 30.0f;               /**< Map width. */
    float height_ = 18.0f;              /**< Map height. */

    std::vector<Rect> walls_;           /**< Static collisions. */
    std::vector<Obstacle> obstacles_;   /**< Breakable/interactive objects. */
    std::vector<Zone> zones_;           /**< Special map regions. */
    std::vector<Vec2> respawnPoints_;   /**< Valid entity spawn locations. */
};
