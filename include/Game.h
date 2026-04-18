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
#include "StageRenderer.h"
#include "BackgroundRenderer.h"
#include "HUD.h"
#include "AudioManager.h"
#include "ParticleSystem.h"
#include "GameState.h"

#include <unordered_map>

class Game {
public:
    Game();
    ~Game();

    bool init();
    void update(float dt);
    void render();
    
    void handleInput(int key, int action);
    void handleSpecialInput(int key, int action);
    void handleMouse(int button, int state, int x, int y);
    void shutdown();

private:
    GameState state_ = GameState::StartMenu;
    void updatePlaying(float dt);
    void renderWorld();
    void renderHUD();
    void renderEntities();

    // Core Systems
    ECSCoordinator ecs_;
    SpriteBatcher spriteRenderer_;
    AnimationSystem animSystem_;
    OrientationSystem orientSystem_;
    AISystem aiSystem_;
    SkeletonSystem skelSystem_;
    ParallaxSystem parallaxSystem_;
    StageRenderer stageRenderer_;
    BackgroundRenderer backgroundRenderer_;
    ParticleSystem particleSystem_;
    std::unique_ptr<ShaderProgram> mainShader_;
    
    Camera camera_;
    Entity player_;
    Entity enemy_;
    std::vector<Entity> entities_;
    HUD hud_;
    AudioManager audioManager_;
    std::unordered_map<int, bool> keyStates_;
    
    float gameTime_ = 0.0f;
    int currentRound_ = 1;
    const int maxRounds_ = 4;
    float roundTimer_ = 0.0f;
    
    ALuint sfxKickHit_ = 0;
    ALuint sfxKickAttempt_ = 0;
    ALuint sfxEnemyKickAttempt_ = 0;

    void resetGame();
    void nextRound();
    void startNextRound();
    void replayRound();
    void updateRoundSelection();
};


