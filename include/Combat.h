/**
 * @file Combat.h
 * @brief Defines structures and classes for managing combat mechanics like missiles and bombs.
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

class Enemy;
class Player;

/**
 * @struct Missile
 * @brief Represents a projectile fired by an entity.
 */
struct Missile {
    math::Vec3 position{0.0f, 0.0f, 0.0f};  /**< Current world position. */
    math::Vec3 direction{0.0f, 0.0f, -1.0f}; /**< Travel direction vector. */
    math::Vec3 velocity{0.0f, 0.0f, 0.0f};  /**< Current velocity vector. */
    float speed = 30.0f;                    /**< Constant speed of the missile. */
    float lifetime = 3.0f;                  /**< Remaining time before the missile expires. */
    bool active = false;                    /**< Flag indicating if the missile is currently in flight. */

    /** @brief Updates the missile's position and lifetime. */
    void update(float dt);
    /** @brief Renders the missile. */
    void render() const;
};

/**
 * @struct Bomb
 * @brief Legacy Bomb structure for combat management.
 */
struct Bomb {
    math::Vec3 position{0.0f, 0.0f, 0.0f}; /**< World position. */
    float timer = 3.0f;                   /**< Fuse timer. */
    float blastRadius = 8.0f;             /**< Radius of explosion effect. */
    bool exploded = false;                /**< Has the bomb exploded? */
    bool active = false;                  /**< Is the bomb placed in the world? */

    /** @brief Updates the bomb fuse and checks for explosion triggers. */
    void update(float dt, std::vector<Enemy>& enemies, Player& player);
    /** @brief Triggers the explosion and deals damage to nearby entities. */
    void explode(std::vector<Enemy>& enemies, Player& player);
};

/**
 * @class CombatManager
 * @brief Manages collections of missiles and bombs in the game world.
 */
class CombatManager {
public:
    /** @brief Spawns a new missile at the given location. */
    void fireMissile(const math::Vec3& from, const math::Vec3& direction);
    /** @brief Places a bomb at the given location. */
    void placeBomb(const math::Vec3& position);
    /** @brief Updates all active missiles and bombs. */
    void updateAll(float dt, std::vector<Enemy>& enemies, Player& player);

    /** @return Reference to the list of active missiles. */
    std::vector<Missile>& missiles() { return missiles_; }
    /** @return Reference to the list of active bombs. */
    std::vector<Bomb>& bombs() { return bombs_; }
    /** @return Const reference to the list of active missiles. */
    const std::vector<Missile>& missiles() const { return missiles_; }
    /** @return Const reference to the list of active bombs. */
    const std::vector<Bomb>& bombs() const { return bombs_; }

private:
    std::vector<Missile> missiles_; /**< Active missiles in the world. */
    std::vector<Bomb> bombs_;       /**< Active bombs in the world. */
};
