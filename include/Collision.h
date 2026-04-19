/**
 * @file Collision.h
 * @brief Defines structures and classes for collision detection and resolution.
 */

#pragma once
#define GL_GLEXT_PROTOTYPES 1
#include <vector>

#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#else
#include <GL/gl.h>
#include <GL/glext.h>
#endif
#include "CustomMath.h"

class Player;
class Enemy;
struct Missile;
struct Bomb;

/**
 * @struct AABB
 * @brief Axis-Aligned Bounding Box for collision detection.
 */
struct AABB {
    math::Vec3 min{0.0f, 0.0f, 0.0f}; /**< Minimum corner of the box. */
    math::Vec3 max{0.0f, 0.0f, 0.0f}; /**< Maximum corner of the box. */

    /**
     * @brief Creates an AABB from a center position and size.
     * @param pos Center position.
     * @param size Dimensions of the box.
     * @return The resulting AABB.
     */
    static AABB fromPositionSize(const math::Vec3& pos, const math::Vec3& size);

    /** @brief Checks if this AABB intersects with another. */
    bool intersects(const AABB& other) const;

    /** @brief Checks if a point is inside this AABB. */
    bool containsPoint(const math::Vec3& point) const;
};

/**
 * @class CollisionManager
 * @brief Manages collision checks and resolutions between various game entities.
 */
class CollisionManager {
public:
    /** @brief Constructor for CollisionManager. */
    CollisionManager();
    /** @brief Destructor for CollisionManager. */
    ~CollisionManager();

    /** @brief Checks collisions between player and enemies. */
    void checkPlayerVsEnemies(Player& player, std::vector<Enemy>& enemies);
    /** @brief Checks collisions between missiles and enemies. */
    void checkMissilesVsEnemies(std::vector<Missile>& missiles, std::vector<Enemy>& enemies);
    /** @brief Checks for entities caught in a bomb's blast radius. */
    void checkBombBlast(Bomb& bomb, std::vector<Enemy>& enemies, Player& player);
    /** @brief Handles player collisions with the environment/terrain. */
    void checkPlayerVsTerrain(Player& player);

    /**
     * @brief Resolves collision between a moving entity and a static obstacle.
     * @param position Reference to the entity's position to be corrected.
     * @param box Reference to the entity's AABB.
     * @param obstacle The static AABB to resolve against.
     */
    void resolveCollision(math::Vec3& position, AABB& box, const AABB& obstacle);

    /** @brief Helper to render an AABB for debugging purposes. */
    void drawAABB(const AABB& box, const math::Vec3& color, const math::Mat4& vp);

private:
    /** @brief Initializes resources for debug rendering. */
    void buildDebugRenderer();

    GLuint debugVAO_ = 0; /**< OpenGL Vertex Array Object for debug drawing. */
    GLuint debugVBO_ = 0; /**< OpenGL Vertex Buffer Object for debug drawing. */
};
