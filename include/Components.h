/**
 * @file Components.h
 * @brief Defines various ECS components and related enums used in the game.
 */

#pragma once

#include <string>
#include <vector>
#include "CustomMath.h"

/**
 * @struct TransformComponent
 * @brief Defines the position, scale, and rotation of an entity in 3D space.
 */
struct TransformComponent {
    math::Vec3 position = {0.0f, 0.0f, 0.0f}; /**< World position. */
    math::Vec3 scale = {1.0f, 1.0f, 1.0f};    /**< Local scale. */
    math::Vec3 rotation = {0.0f, 0.0f, 0.0f}; /**< Rotation in Euler angles (degrees). */
};

/**
 * @struct SpriteComponent
 * @brief Contains data for rendering a 2D sprite.
 */
struct SpriteComponent {
    std::string textureName;              /**< Name of the texture in ResourceManager. */
    float color[4] = {1.0f, 1.0f, 1.0f, 1.0f}; /**< RGBA color tint. */
    float uvRect[4] = {0.0f, 0.0f, 1.0f, 1.0f}; /**< UV rectangle {u, v, width, height}. */
    bool flipX = false;                   /**< Whether to flip the sprite horizontally. */
};

/**
 * @struct VelocityComponent
 * @brief Tracks the movement velocity and grounded state of an entity.
 */
struct VelocityComponent {
    math::Vec3 velocity = {0.0f, 0.0f, 0.0f}; /**< Current velocity vector. */
    bool isGrounded = false;                 /**< true if the entity is on the ground. */
};

/** @enum AttackType
 * @brief Categorizes different types of attacks available to characters.
 */
enum class AttackType { Kick, Punch, Knife, Gun };

/**
 * @struct CombatComponent
 * @brief Manages combat state, including attacks and damage.
 */
struct CombatComponent {
  bool isAttacking = false;           /**< Is the entity currently performing an attack? */
  float attackTimer = 0.0f;           /**< Time remaining in the current attack animation. */
  float attackDuration = 0.5f;        /**< Total duration of the attack animation. */
  float damage = 15.0f;               /**< Damage dealt by the entity's attack. */
  AttackType activeAttack = AttackType::Kick; /**< Currently selected attack type. */
};

/**
 * @struct SkeletonComponent
 * @brief Represents a skeletal structure for hierarchical animation.
 */
struct SkeletonComponent {
    /** @struct Bone
     * @brief Individual bone in a skeleton.
     */
    struct Bone {
        int parent = -1; /**< Index of the parent bone, or -1 for root. */
        math::Vec3 offset = {0.0f, 0.0f, 0.0f}; /**< Offset from parent bone. */
        math::Vec3 rotation = {0.0f, 0.0f, 0.0f}; /**< Local rotation of the bone. */
        float length = 1.0f; /**< Physical length of the bone for rendering. */
        math::Vec3 worldPos; /**< Calculated world position. */
        math::Mat4 modelMatrix; /**< Calculated model matrix for the bone. */
    };
    std::vector<Bone> bones; /**< List of bones in the skeleton. */
    std::string atlasName;   /**< Texture atlas associated with this skeleton. */
};

/** @enum Direction
 * @brief Represents horizontal facing direction.
 */
enum class Direction {
    Left,
    Right
};

/**
 * @struct DirectionComponent
 * @brief Tracks which direction an entity is facing.
 */
struct DirectionComponent {
    Direction direction = Direction::Right; /**< Current facing direction. */
};

/** @enum AIState
 * @brief Different behavioral states for AI entities.
 */
enum class AIState {
    Idle,
    Chase,
    Attack,
    Cooldown
};

/**
 * @struct AIComponent
 * @brief Contains configuration and state for AI decision making.
 */
struct AIComponent {
    AIState state = AIState::Idle; /**< Current AI behavior state. */
    float stateTimer = 0.0f;       /**< Timer for state-specific durations. */
    float attackRange = 2.0f;      /**< Distance threshold to trigger attacks. */
    float detectionRange = 15.0f;  /**< Distance threshold to detect targets. */
};

/**
 * @struct HealthComponent
 * @brief Tracks the health and vitality of an entity.
 */
struct HealthComponent {
    float maxHealth = 100.0f;     /**< Maximum possible health. */
    float currentHealth = 100.0f; /**< Current remaining health. */
    bool isAlive = true;          /**< false if the entity is dead. */
};

