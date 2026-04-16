#pragma once

#include <array>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "AudioManager.h"
#include "Camera.h"
#include "Collision.h"
#include "Combat.h"
#include "Enemy.h"
#include "ParticleSystem.h"
#include "AnimationSystem.h"

enum class GameState {
    MENU,
    PLAYING,
    BOSS_FIGHT,
    VICTORY,
    GAME_OVER
};

class Game {
public:
    bool init();
    void update(float deltaTime);
    void render();
    void shutdown();

    void handleInput(int key, int action);
    void handleMouse(float xOffset, float yOffset);

private:
    struct BossData {
        bool active = false;
        float hp = 500.0f;
        float speed = 2.0f;
        float missileCooldown = 0.0f;
        glm::vec3 position{0.0f, 0.0f, -25.0f};
    };

    void updateMenu(float dt);
    void updatePlaying(float dt);
    void updateBossFight(float dt);
    void updateHUD(float dt);

    void spawnWave(int waveNumber);
    void onWaveClear();
    void fireBossVolley();

    // Sprite-based rendering helpers
    void renderEntities();
    void renderParticles();

    void renderWorld();
    void renderHUD();

    std::array<bool, GLFW_KEY_LAST + 1> keyState_{};

    GameState gameState_ = GameState::MENU;

    Player player_; // Keeping for now, will refactor to Entity later
    Camera camera_;
    CombatManager combat_;
    ParticleSystem particles_;
    EnemyManager enemies_;
    CollisionManager collisions_;
    AudioManager audio_;
    
    // ECS Systems
    ECSCoordinator ecs_;
    AnimationSystem animSystem_;
    SkeletonSystem skelSystem_;
    std::vector<Entity> entities_;
    Entity playerEntity_;

    SpriteBatcher spriteRenderer_;
    GLuint spriteShader_ = 0;

    BossData boss_;

    int waveNumber_ = 1;
    int score_ = 0;
    float gameTime_ = 0.0f;
    float footstepTimer_ = 0.0f;

    GLuint floorVAO_ = 0;
    GLuint floorVBO_ = 0;
    GLuint whiteTexture_ = 0;

    ALuint bgmBuffer_ = 0;
    ALuint missileBuffer_ = 0;
    ALuint explosionBuffer_ = 0;
    ALuint footstepBuffer_ = 0;
    ALuint hitBuffer_ = 0;
    ALuint bgmSource_ = 0;
    ALuint footstepsSource_ = 0;

    bool initialized_ = false;
};
