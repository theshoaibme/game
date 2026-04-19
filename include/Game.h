/**
 * @file Game.h
 * @brief Defines the main Game class that orchestrates the engine and gameplay loop.
 */

#pragma once

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <string>
#include <vector>
#include <memory>
#include "ShaderProgram.h"
#include "Camera.h"
#include "ECS.h"
#include "SpriteBatcher.h"
#include "ResourceManager.h"
#include "AnimationSystem.h"
#include "OrientationSystem.h"
#include "AISystem.h"
#include "SkeletonSystem.h"
#include "CustomMath.h"
#include "ParallaxSystem.h"
#include "BackgroundRenderer.h"
#include "HUD.h"
#include "AudioManager.h"
#include "ParticleSystem.h"
#include "GameState.h"

#include <unordered_map>

/**
 * @class Game
 * @brief Core class responsible for game initialization, main loop, and system coordination.
 */
class Game {
public:
    /** @brief Constructor. */
    Game();
    /** @brief Destructor. */
    ~Game();

    /**
     * @brief Initializes the game engine, resources, and initial state.
     * @return true if initialization was successful, false otherwise.
     */
    bool init();

    /**
     * @brief Advances the game state by one frame.
     * @param dt Delta time since the last frame.
     */
    void update(float dt);

    /** @brief Renders the entire game scene. */
    void render();
    
    /** @brief Handles keyboard input events. */
    void handleInput(int key, int action);
    /** @brief Handles special keyboard input events (e.g., arrows). */
    void handleSpecialInput(int key, int action);
    /** @brief Handles mouse input events. */
    void handleMouse(int button, int state, int x, int y);
    /** @brief Shuts down the game engine and cleans up resources. */
    void shutdown();

private:
    GameState state_ = GameState::StartMenu; /**< Current overall state of the game. */

    /** @brief Internal update logic for the 'Playing' state. */
    void updatePlaying(float dt);
    /** @brief Renders the 3D world (entities, background). */
    void renderWorld();
    /** @brief Renders the 2D heads-up display. */
    void renderHUD();
    /** @brief Renders all entities in the ECS. */
    void renderEntities();

    // Core Systems
    ECSCoordinator ecs_;                  /**< Entity Component System coordinator. */
    SpriteBatcher spriteRenderer_;         /**< Batch renderer for 2D sprites. */
    AnimationSystem animSystem_;           /**< System for skeletal animations. */
    OrientationSystem orientSystem_;       /**< System for entity orientation/facing. */
    AISystem aiSystem_;                   /**< System for AI behavior. */
    SkeletonSystem skelSystem_;             /**< System for skeletal structure management. */
    ParallaxSystem parallaxSystem_;         /**< System for parallax movement effects. */
    BackgroundRenderer backgroundRenderer_; /**< Renderer for background layers. */
    ParticleSystem particleSystem_;        /**< System for visual particle effects. */
    std::unique_ptr<ShaderProgram> mainShader_; /**< Main OpenGL shader program. */
    
    Camera camera_;                       /**< Virtual camera for viewing the scene. */
    Entity player_;                       /**< Entity ID of the player character. */
    Entity enemy_;                        /**< Entity ID of the main enemy. */
    std::vector<Entity> entities_;         /**< List of all managed entities. */
    HUD hud_;                             /**< Heads-up display manager. */
    AudioManager audioManager_;           /**< Sound and music manager. */
    std::unordered_map<int, bool> keyStates_; /**< Tracks current state of all keys. */
    
    float gameTime_ = 0.0f;               /**< Total elapsed game time. */
    int currentRound_ = 1;                /**< Current match round number. */
    const int maxRounds_ = 4;             /**< Maximum number of rounds in a match. */
    float roundTimer_ = 0.0f;             /**< Timer for the current round. */
    
    ALuint sfxKickHit_ = 0;               /**< Sound buffer for kick hit effect. */
    ALuint sfxKickAttempt_ = 0;           /**< Sound buffer for player kick attempt. */
    ALuint sfxEnemyKickAttempt_ = 0;       /**< Sound buffer for enemy kick attempt. */

    /** @brief Resets the game to the initial state. */
    void resetGame();
    /** @brief Advances to the next round or game over state. */
    void nextRound();
    /** @brief Resets entities and starts the next round. */
    void startNextRound();
    /** @brief Replays the current round. */
    void replayRound();
    /** @brief Updates character attack types based on current round. */
    void updateRoundSelection();
};


