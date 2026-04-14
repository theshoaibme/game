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
#include "Player.h"
#include "ShaderProgram.h"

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

    void renderCharacter(const glm::vec3& worldPos,
                         float phase,
                         float yawRadians,
                         const glm::vec3& frontColor,
                         const glm::vec3& backColor);
    void drawCharacterSegment(const glm::mat4& root,
                              const glm::vec3& a,
                              const glm::vec3& b,
                              float thickness,
                              const glm::vec3& color);
    void drawCharacterSphere(const glm::mat4& root,
                             const glm::vec3& center,
                             float radius,
                             const glm::vec3& color);

    void renderWorld();
    void renderHUD();

    std::array<bool, GLFW_KEY_LAST + 1> keyState_{};

    GameState gameState_ = GameState::MENU;

    Player player_;
    Camera camera_;
    CombatManager combat_;
    ParticleSystem particles_;
    EnemyManager enemies_;
    CollisionManager collisions_;
    AudioManager audio_;
    ShaderProgram worldShader_;

    BossData boss_;

    int waveNumber_ = 1;
    int score_ = 0;
    float gameTime_ = 0.0f;
    float footstepTimer_ = 0.0f;

    GLuint floorVAO_ = 0;
    GLuint floorVBO_ = 0;
    GLuint whiteTexture_ = 0;
    GLuint characterCubeVAO_ = 0;
    GLuint characterCubeVBO_ = 0;
    GLuint characterSphereVAO_ = 0;
    GLuint characterSphereVBO_ = 0;
    GLsizei characterSphereVertexCount_ = 0;

    ALuint bgmBuffer_ = 0;
    ALuint missileBuffer_ = 0;
    ALuint explosionBuffer_ = 0;
    ALuint footstepBuffer_ = 0;
    ALuint hitBuffer_ = 0;
    ALuint bgmSource_ = 0;
    ALuint footstepsSource_ = 0;

    bool initialized_ = false;
};
