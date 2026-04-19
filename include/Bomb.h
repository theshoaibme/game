/**
 * @file Bomb.h
 * @brief Defines the Bomb class for managing explosive entities.
 */

#pragma once

#include "Types.h"

/**
 * @class Bomb
 * @brief Manages the state, physics, and explosion logic of bombs.
 */
class Bomb {
public:
    /**
     * @brief Constructor for a Bomb.
     * @param ownerId Entity ID of the bomb's owner.
     * @param type Type of the bomb (e.g., Normal, Sticky).
     * @param position Initial world position of the bomb.
     */
    Bomb(int ownerId, BombType type, const Vec2& position);

    /**
     * @brief Updates the bomb's state (fuse, physics, etc.).
     * @param dt Delta time since the last frame.
     */
    void update(float dt);

    /** @return true if the fuse has reached zero and it's time to explode. */
    bool shouldExplode() const;
    /** @return true if the bomb has finished its lifecycle (exploded and effects done). */
    bool isExpired() const;
    /** @return true if the bomb has already triggered its explosion. */
    bool isExploded() const;

    /** @brief Marks the bomb as having exploded. */
    void markExploded();
    /** @brief Marks the bomb as expired and ready for removal. */
    void setExpired();

    /** @return The entity ID of the owner. */
    int getOwnerId() const;
    /** @return The type of the bomb. */
    BombType getType() const;
    /** @return The current world position of the bomb. */
    const Vec2& getPosition() const;
    /** @brief Sets the world position of the bomb. */
    void setPosition(const Vec2& p);

    /** @return Remaining fuse time in seconds. */
    float getFuse() const;
    /** @return Total fuse duration in seconds. */
    float getMaxFuse() const;
    /** @return Blast radius of the explosion. */
    float getRadius() const;
    /** @return Damage dealt at the center of the explosion. */
    float getDamage() const;

    /** @return true if the bomb is currently attached to an entity. */
    bool isStickyAttached() const;
    /** @brief Attaches the bomb to a specific enemy entity. */
    void attachToEnemy(int enemyId);
    /** @return The ID of the enemy the bomb is attached to, or -1 if none. */
    int getAttachedEnemyId() const;

    /** @brief Attaches the bomb to static geometry. */
    void attachToStatic();

    /** @brief Sets the duration of the smoke effect after explosion. */
    void setSmokeDuration(float v);
    /** @return Current smoke effect duration. */
    float getSmokeDuration() const;

    /** @brief Sets the duration of the flash effect on explosion. */
    void setFlashDuration(float v);
    /** @return Current flash effect duration. */
    float getFlashDuration() const;

private:
    /** @brief Internal helper to set attributes based on the bomb type. */
    void configureByType();

    int ownerId_;        /**< ID of the entity that threw the bomb. */
    BombType type_;      /**< Categorical type of the bomb. */
    Vec2 position_;      /**< Current 2D position in world space. */

    float fuse_ = 2.0f;     /**< Countdown timer until explosion. */
    float maxFuse_ = 2.0f;  /**< Initial fuse duration. */
    float radius_ = 1.8f;   /**< Area of effect radius. */
    float damage_ = 22.0f;  /**< Damage potency. */

    bool exploded_ = false; /**< Has the explosion event triggered? */
    bool expired_ = false;  /**< Is the bomb ready to be deleted? */

    bool stickyAttached_ = false; /**< Attachment status for sticky bombs. */
    int attachedEnemyId_ = -1;    /**< Target of attachment. */

    float smokeDuration_ = 0.0f; /**< Timer for smoke visual effect. */
    float flashDuration_ = 0.0f; /**< Timer for flash visual effect. */
};
