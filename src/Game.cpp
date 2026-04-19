/**
 * @file Game.cpp
 * @brief Main game loop and engine logic implementation.
 */

#define GL_SILENCE_DEPRECATION
#include "Game.h"
#include <iostream>
#ifdef __APPLE__
#include <OpenGL/gl.h>
#else
#endif
#ifdef __APPLE__
#include <GLUT/glut.h>
#include <OpenGL/glu.h>
#else
#endif
#include "HUD.h"
#include "Localization.h"
#include "Types.h"

namespace {
}

/** @brief Constructor. Initializes the default camera position. */
Game::Game() : camera_(math::Vec3(0.0f, 0.5f, 34.0f)) {}

/** @brief Destructor. */
Game::~Game() {}

/**
 * @brief Initializes all game systems, resources, and entities.
 * 
 * Loads textures, shaders, audio, and sets up the initial ECS state for
 * the player and enemy.
 * 
 * @return true if initialization succeeded.
 */
bool Game::init() {
  std::cout << "[GAME] Initializing High-Fidelity Engine..." << std::endl;
  
  // Initialize Particle System (OpenGL context is valid here)
  particleSystem_.initBuffers();

  LocalizationManager::getInstance().init();
  LocalizationManager::getInstance().setLanguage(
      LocalizationManager::Language::English);
  if (!spriteRenderer_.init())
    return false;

  audioManager_.init();
  ALuint bgMusic = audioManager_.loadSound("music/themes_music.wav");
  audioManager_.playSound(bgMusic, math::Vec3(0, 0, 0), 0.5f, true);

  sfxKickHit_ = audioManager_.loadSound("music/kick-sound.wav");
  sfxKickAttempt_ = audioManager_.loadSound("music/hummmh.wav");
  sfxEnemyKickAttempt_ = audioManager_.loadSound("music/huaaaah.wav");

  ResourceManager &rm = ResourceManager::getInstance();
  rm.loadTexture("assets/textures/background/background_1.png", "background_1");
  rm.loadTexture("assets/textures/background/background_2.png", "background_2");

  // Shader Initialization
  mainShader_ = std::make_unique<ShaderProgram>();
  if (!mainShader_->loadFromFile("shaders/sprite_vertex.glsl",
                                 "shaders/sprite_fragment.glsl")) {
    std::cerr << "[ERROR] Failed to load shaders!" << std::endl;
    return false;
  }

  // Background Initialization (3 Layers for Depth)
  std::vector<const char *> bgLayers = {
      "assets/textures/background/background_1.png", // Far
      "assets/textures/background/background_2.png", // Mid
  };
  backgroundRenderer_.init(bgLayers);
  backgroundRenderer_.setParallaxScale(0.15f);

  // Character Initialization (Hero on Right, Enemy on Left - at Screen Edges)
  player_ = ecs_.createEntity();
  TransformComponent playerTrans;
  playerTrans.position = {11.0f, -8.5f, 0.0f}; // Further Right, Grounded at -13.0 with 9.0h
  playerTrans.scale = {4.5f, 9.0f, 1.0f};       // Increased size
  ecs_.addComponent(player_, playerTrans);

  SpriteComponent playerRender;
  playerRender.textureName = "hero_root";
  playerRender.uvRect[1] = 1.0f;  // Flip Y start
  playerRender.uvRect[3] = -1.0f; // Flip Y height
  rm.loadTexture("assets/textures/character/default/hero/root.png", "hero_root");
  rm.loadTexture("assets/textures/character/default/hero/root_fliped.png", "hero_root_fliped");
  ecs_.addComponent(player_, playerRender);

  DirectionComponent playerDir;
  playerDir.direction =
      Direction::Left; // Hero on right side should face Left initially
  ecs_.addComponent(player_, playerDir);

  CombatComponent playerCombat;
  ecs_.addComponent(player_, playerCombat);

  VelocityComponent playerVel;
  ecs_.addComponent(player_, playerVel);

  HealthComponent playerHealth;
  playerHealth.maxHealth = 300.0f;
  playerHealth.currentHealth = 300.0f;
  ecs_.addComponent(player_, playerHealth);

  enemy_ = ecs_.createEntity();
  TransformComponent enemyTrans;
  enemyTrans.position = {-11.0f, -8.5f, 0.0f}; // Further Left
  enemyTrans.scale = {4.5f, 9.0f, 1.0f};       // Increased size
  ecs_.addComponent(enemy_, enemyTrans);

  SpriteComponent enemyRender;
  enemyRender.textureName = "enemy_root";
  enemyRender.uvRect[1] = 1.0f;  // Flip Y start
  enemyRender.uvRect[3] = -1.0f; // Flip Y height
  rm.loadTexture("assets/textures/character/default/enemy/root.png", "enemy_root");
  rm.loadTexture("assets/textures/character/default/enemy/root_fliped.png", "enemy_root_fliped");
  ecs_.addComponent(enemy_, enemyRender);

  DirectionComponent enemyDir;
  enemyDir.direction =
      Direction::Right; // Enemy on left side should face Right initially
  ecs_.addComponent(enemy_, enemyDir);

  AIComponent enemyAI;
  enemyAI.state = AIState::Chase;
  enemyAI.attackRange = 4.5f;   // Matches scale.x
  enemyAI.detectionRange = 30.0f;
  ecs_.addComponent(enemy_, enemyAI);

  CombatComponent enemyCombat;
  ecs_.addComponent(enemy_, enemyCombat);

  VelocityComponent enemyVel;
  ecs_.addComponent(enemy_, enemyVel);

  HealthComponent enemyHealth;
  enemyHealth.maxHealth = 300.0f;
  enemyHealth.currentHealth = 300.0f;
  ecs_.addComponent(enemy_, enemyHealth);

  // Load Jump Textures (3 Frames each + Flipped versions)
  for (int i = 1; i <= 3; ++i) {
      std::string frame = std::to_string(i);
      // Hero
      rm.loadTexture(("assets/textures/character/jump/hero/frame_" + frame + ".png").c_str(), "hero_jump_" + frame);
      rm.loadTexture(("assets/textures/character/jump/hero/frame_" + frame + "_fliped.png").c_str(), "hero_jump_" + frame + "_fliped");
      // Enemy
      rm.loadTexture(("assets/textures/character/jump/enemy/frame_" + frame + ".png").c_str(), "enemy_jump_" + frame);
      rm.loadTexture(("assets/textures/character/jump/enemy/frame_" + frame + "_fliped.png").c_str(), "enemy_jump_" + frame + "_fliped");
  }

  // Load Kick Textures (Default and Flipped)
  for (int i = 1; i <= 5; ++i) {
    std::string frame = std::to_string(i);
    // Hero
    rm.loadTexture(("assets/textures/character/kick/hero/frame_" + frame + ".png").c_str(), "hero_kick_" + frame);
    rm.loadTexture(("assets/textures/character/kick/hero/frame_" + frame + "_fliped.png").c_str(), "hero_kick_" + frame + "_fliped");
    // Enemy
    rm.loadTexture(("assets/textures/character/kick/enemy/frame_" + frame + ".png").c_str(), "enemy_kick_" + frame);
    rm.loadTexture(("assets/textures/character/kick/enemy/frame_" + frame + "_fliped.png").c_str(), "enemy_kick_" + frame + "_fliped");
  }

  // Load Run Textures (6 Frames for Hero + Flipped versions)
  for (int i = 1; i <= 6; ++i) {
      std::string frame = std::to_string(i);
      // Hero
      rm.loadTexture(("assets/textures/character/run/hero/frame_" + frame + "_fliped.png").c_str(), "hero_run_" + frame);
      rm.loadTexture(("assets/textures/character/run/hero/frame_" + frame + ".png").c_str(), "hero_run_" + frame + "_fliped");
  }

  entities_.push_back(player_);
  entities_.push_back(enemy_);

  updateRoundSelection();
  return true;
}

/**
 * @brief Resets the game to its initial state.
 */
void Game::resetGame() {
    currentRound_ = 1;
    state_ = GameState::StartMenu;
    gameTime_ = 0.0f;
    
    auto& pHealth = ecs_.getComponent<HealthComponent>(player_);
    pHealth.maxHealth = 300.0f;
    pHealth.currentHealth = 300.0f;
    pHealth.isAlive = true;
    auto& pTrans = ecs_.getComponent<TransformComponent>(player_);
    pTrans.position = math::Vec3(15.0f, -10.0f, 0.0f);
    
    auto& eHealth = ecs_.getComponent<HealthComponent>(enemy_);
    eHealth.maxHealth = 300.0f;
    eHealth.currentHealth = 300.0f;
    eHealth.isAlive = true;
    auto& eTrans = ecs_.getComponent<TransformComponent>(enemy_);
    eTrans.position = math::Vec3(-15.0f, -10.0f, 0.0f);

    updateRoundSelection();
}

/**
 * @brief Logic for transitioning to the next round or game over state.
 */
void Game::nextRound() {
    if (currentRound_ >= maxRounds_) {
        state_ = GameState::GameOver;
    } else {
        state_ = GameState::RoundOver;
    }
}

/**
 * @brief Advances the round counter and resets entity positions.
 */
void Game::startNextRound() {
    currentRound_++;
    replayRound();
}

/**
 * @brief Resets the current round without advancing the round counter.
 */
void Game::replayRound() {
    state_ = GameState::Playing;
    
    auto& pHealth = ecs_.getComponent<HealthComponent>(player_);
    pHealth.maxHealth = 300.0f;
    pHealth.currentHealth = 300.0f;
    pHealth.isAlive = true;
    
    auto& eHealth = ecs_.getComponent<HealthComponent>(enemy_);
    eHealth.maxHealth = 300.0f;
    eHealth.currentHealth = 300.0f;
    eHealth.isAlive = true;

    // Reset positions
    auto& pTrans = ecs_.getComponent<TransformComponent>(player_);
    pTrans.position = math::Vec3(11.0f, -8.5f, 0.0f);
    
    auto& eTrans = ecs_.getComponent<TransformComponent>(enemy_);
    eTrans.position = math::Vec3(-11.0f, -8.5f, 0.0f);

    updateRoundSelection();
}

/**
 * @brief Automatically selects the player's active attack type based on the current round.
 */
void Game::updateRoundSelection() {
    if (ecs_.hasComponent<CombatComponent>(player_)) {
        auto& pCombat = ecs_.getComponent<CombatComponent>(player_);
        if (currentRound_ == 1) pCombat.activeAttack = AttackType::Kick;
        else if (currentRound_ == 2) pCombat.activeAttack = AttackType::Punch;
        else if (currentRound_ == 3) pCombat.activeAttack = AttackType::Knife;
        else if (currentRound_ == 4) pCombat.activeAttack = AttackType::Gun;
    }
}

/**
 * @brief Core update loop for game logic, physics, and input handling.
 * 
 * @param dt Delta time since the last frame.
 */
void Game::update(float dt) {
  gameTime_ += dt;

  // Fixed Camera at Center (Hero starts on Right, Enemy on Left)
  camera_.setPosition({0.0f, camera_.getPosition().y, 34.0f});
  audioManager_.updateListenerPosition(camera_.getPosition(), math::Vec3(0, 0, -1));

  // Physics / Gravity System
  const float gravity = 25.0f;
  const float groundY = -13.0f; // Lowered further to reach visual floor bottom

  for (Entity i = 0; i < MAX_ENTITIES; ++i) {
    if (ecs_.hasComponent<TransformComponent>(i) &&
        ecs_.hasComponent<VelocityComponent>(i)) {
      auto &trans = ecs_.getComponent<TransformComponent>(i);
      auto &vel = ecs_.getComponent<VelocityComponent>(i);

      // Apply Gravity
      if (!vel.isGrounded) {
        vel.velocity.y -= gravity * dt;
      }

      // Death Check
      if (ecs_.hasComponent<HealthComponent>(i)) {
          if (!ecs_.getComponent<HealthComponent>(i).isAlive) {
              vel.velocity.x = 0;
              vel.velocity.y = 0;
              // Change to a darker color if dead
              if (ecs_.hasComponent<SpriteComponent>(i)) {
                  auto& s = ecs_.getComponent<SpriteComponent>(i);
                  s.color[0] = 0.5f; s.color[1] = 0.5f; s.color[2] = 0.5f;
              }
              continue; 
          }
      }

      // Update Position
      trans.position.y += vel.velocity.y * dt;
      trans.position.x += vel.velocity.x * dt;

      // Screen Boundary Clamping
      if (trans.position.x > 24.0f) trans.position.x = 24.0f;
      if (trans.position.x < -24.0f) trans.position.x = -24.0f;


      // Ground Check
      float feetY = trans.position.y - (trans.scale.y * 0.5f);
      if (feetY <= groundY) {
        trans.position.y = groundY + (trans.scale.y * 0.5f);
        vel.velocity.y = 0.0f;
        vel.isGrounded = true;
      } else {
        vel.isGrounded = false;
      }

    }
  }

  // Check for Death/Round Over state
  bool playerDead = ecs_.hasComponent<HealthComponent>(player_) && !ecs_.getComponent<HealthComponent>(player_).isAlive;
  bool enemyDead = ecs_.hasComponent<HealthComponent>(enemy_) && !ecs_.getComponent<HealthComponent>(enemy_).isAlive;

  if (playerDead && state_ == GameState::Playing) {
      state_ = GameState::GameOver;
  }
  
  if (enemyDead && state_ == GameState::Playing) {
      nextRound();
  }

  animSystem_.update(dt, ecs_, entities_);
  orientSystem_.update(ecs_, entities_);
  particleSystem_.update(dt);
  hud_.update(dt);

  if (state_ == GameState::Playing) {
      aiSystem_.update(dt, ecs_, entities_, player_, audioManager_, sfxKickHit_, sfxEnemyKickAttempt_, particleSystem_, hud_);
  }

  // --- REAL-LIFE PLAYER CONTROLS ---
  if (state_ == GameState::Playing && ecs_.hasComponent<HealthComponent>(player_) && 
      ecs_.getComponent<HealthComponent>(player_).isAlive) {
    auto &pTrans = ecs_.getComponent<TransformComponent>(player_);
    auto &pVel = ecs_.getComponent<VelocityComponent>(player_);
    auto &pCombat = ecs_.getComponent<CombatComponent>(player_);

    // 1. Movement
    float moveX = 0.0f;
    if (keyStates_['a'] || keyStates_['A'] || keyStates_[GLUT_KEY_LEFT + 1000]) moveX -= 1.0f;
    if (keyStates_['d'] || keyStates_['D'] || keyStates_[GLUT_KEY_RIGHT + 1000]) moveX += 1.0f;

    float speed = 8.0f;
    if (keyStates_[1001]) speed = 15.0f; // Run speed

    pVel.velocity.x = moveX * speed;

    if (moveX != 0.0f) {
      if (ecs_.hasComponent<DirectionComponent>(player_)) {
        ecs_.getComponent<DirectionComponent>(player_).direction =
            (moveX > 0) ? Direction::Right : Direction::Left;
      }
    }

    // 2. Jump
    if (keyStates_['w'] || keyStates_['W'] || keyStates_[GLUT_KEY_UP + 1000] || keyStates_[' ']) {
      if (pVel.isGrounded) {
        pVel.velocity.y = 15.0f;
        pVel.isGrounded = false;
      }
    }

    // 3. Unified Attack (F or J)
    if (keyStates_['f'] || keyStates_['F'] || keyStates_['j'] || keyStates_['J']) {
      if (!pCombat.isAttacking) {
        pCombat.isAttacking = true;
        pCombat.attackTimer = pCombat.attackDuration; // Set to duration for countdown

        // Play attempt sound (hummmh)
        audioManager_.playSound(sfxKickAttempt_, pTrans.position, 1.0f, false);

        // Damage calculation (One button for all attacks)
        if (ecs_.hasComponent<TransformComponent>(enemy_) && 
            ecs_.hasComponent<HealthComponent>(enemy_)) {
          auto &eTrans = ecs_.getComponent<TransformComponent>(enemy_);
          auto &eHealth = ecs_.getComponent<HealthComponent>(enemy_);
          
          float dist = std::abs(pTrans.position.x - eTrans.position.x);
          if (dist < 4.5f && eHealth.isAlive) {
            eHealth.currentHealth -= 15.0f;
            
            // Spawn Effects
            math::Vec3 hitPos = eTrans.position;
            hitPos.y += 2.0f; // Aim for chest height
            float dir = (pTrans.position.x < eTrans.position.x) ? 1.0f : -1.0f;
            particleSystem_.spawnBlood(hitPos, math::Vec3(dir * 2.0f, 1.0f, 0.0f));
            
            if (pCombat.activeAttack == AttackType::Kick) {
                particleSystem_.spawnHitSpark(hitPos, math::Vec3(1.0f, 0.8f, 0.2f));
                hud_.spawnCombatText(hitPos, "KICK", math::Vec4(1, 0.5, 0, 1));
            } else if (pCombat.activeAttack == AttackType::Punch) {
                particleSystem_.spawnHitSpark(hitPos, math::Vec3(0.9f, 0.9f, 0.9f));
                hud_.spawnCombatText(hitPos, "PUNCH", math::Vec4(0.8, 0.8, 1, 1));
            } else {
                particleSystem_.spawnHitSpark(hitPos, math::Vec3(1, 0, 0));
                hud_.spawnCombatText(hitPos, "HIT", math::Vec4(1, 0, 0, 1));
            }

            // Play hit sound (kick-sound) if it's a kick or any hit for now as requested
            audioManager_.playSound(sfxKickHit_, eTrans.position, 1.0f, false);

            if (eHealth.currentHealth <= 0) {
              eHealth.currentHealth = 0;
              eHealth.isAlive = false;
            }
          }
        }
      }
    }

    // 4. Attack Selection (1-4)
    if (keyStates_['1']) pCombat.activeAttack = AttackType::Kick;
    if (keyStates_['2']) pCombat.activeAttack = AttackType::Punch;
    if (keyStates_['3']) pCombat.activeAttack = AttackType::Knife;
    if (keyStates_['4']) pCombat.activeAttack = AttackType::Gun;
  }
}

/**
 * @brief Top-level render call. Clears buffers and delegates to renderWorld.
 */
void Game::render() {
  glClear(GL_COLOR_BUFFER_BIT |
          GL_DEPTH_BUFFER_BIT); // Clear depth buffer for Z-index
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  renderWorld();
}

/**
 * @brief Renders the game world, including backgrounds, entities, health bars, and particles.
 */
void Game::renderWorld() {
  mainShader_->use();

  math::Mat4 projection =
      math::Mat4::perspective(45.0f, 16.0f / 9.0f, 0.1f, 1000.0f);
  math::Vec3 camPos = camera_.getPosition();
  math::Mat4 view = math::Mat4::lookAt(
      camPos, math::Vec3(camPos.x, camPos.y, 0.0f), math::Vec3(0, 1, 0));

  spriteRenderer_.begin(projection * view);
  spriteRenderer_.setTime(gameTime_);

  // 0. Background Layer (Drawn First - Static)
  glDisable(GL_DEPTH_TEST);
  backgroundRenderer_.draw(spriteRenderer_, math::Vec2(0.0f, 0.0f));

  glEnable(GL_DEPTH_TEST);

  // 1. Entities (Characters)
  // We loop through all possible entities and draw those with RenderComponent
  for (Entity i = 0; i < MAX_ENTITIES; ++i) {
    if (ecs_.hasComponent<TransformComponent>(i) &&
        ecs_.hasComponent<SpriteComponent>(i)) {
      auto &trans = ecs_.getComponent<TransformComponent>(i);
      auto &sprite = ecs_.getComponent<SpriteComponent>(i);

      float* color = sprite.color;
      GLuint tex =
          ResourceManager::getInstance().getTexture(sprite.textureName);
      spriteRenderer_.draw(
          tex, trans.position, math::Vec2(trans.scale.x, trans.scale.y),
          trans.rotation.z, color, sprite.uvRect, sprite.flipX);
    }
  }

  // 2. Health Bars
  spriteRenderer_.setMode(4); // Solid Color Mode
  if (state_ == GameState::Playing) {
    for (Entity i = 0; i < MAX_ENTITIES; ++i) {
      if (ecs_.hasComponent<TransformComponent>(i) &&
          ecs_.hasComponent<HealthComponent>(i)) {
      auto &trans = ecs_.getComponent<TransformComponent>(i);
      auto &health = ecs_.getComponent<HealthComponent>(i);

      if (!health.isAlive) continue;

      float healthPercent = health.currentHealth / health.maxHealth;
      float barWidth = 3.0f; // Slightly wider
      float barHeight = 0.4f;

      // Bar position: above head
      math::Vec3 barPos = trans.position;
      barPos.y += trans.scale.y * 0.55f;
      barPos.z += 0.1f; // Slightly in front

      // Background (Black Border/Back)
      float black[4] = {0.0f, 0.0f, 0.0f, 1.0f};
      float fullUV[4] = {0.0f, 0.0f, 1.0f, 1.0f};
      spriteRenderer_.draw(0, barPos, math::Vec2(barWidth + 0.1f, barHeight + 0.1f), 0.0f, black,
                           fullUV, false);

      // Inner Background (Dark Red/Gray)
      float dark[4] = {0.2f, 0.1f, 0.1f, 1.0f};
      spriteRenderer_.draw(0, barPos, math::Vec2(barWidth, barHeight), 0.0f, dark,
                           fullUV, false);

      // Foreground (Green to Red Gradient)
      float redVal = 1.0f - healthPercent;
      float greenVal = healthPercent;
      float fgColor[4] = {redVal, greenVal, 0.0f, 1.0f};
      
      math::Vec3 fgPos = barPos;
      fgPos.x -= (1.0f - healthPercent) * (barWidth * 0.5f); // Shift to keep left-aligned
      fgPos.z += 0.01f; // In front of background
      spriteRenderer_.draw(0, fgPos, math::Vec2(barWidth * healthPercent, barHeight),
                           0.0f, fgColor, fullUV, false);
      }
    }
  }
  spriteRenderer_.setMode(0); // Back to texture mode
  spriteRenderer_.end();

  // Render Particles
  particleSystem_.render(projection * view);



  glEnable(GL_DEPTH_TEST);
  
  // Render HUD last
  renderHUD();
  
  // Render Combat Texts (Overlay)
  mainShader_->use();
  spriteRenderer_.begin(projection * view);
  hud_.drawCombatTexts(spriteRenderer_, projection * view);
  spriteRenderer_.end();
}

/** @brief Delegates rendering to the HUD system. */
void Game::renderHUD() {
  hud_.render(ecs_, player_, enemy_, currentRound_, state_);
}

/** @brief Handles standard keyboard input events. */
void Game::handleInput(int key, int action) {
  keyStates_[key] = (action == 1);
  
  // Track Shift modifier
  int mods = glutGetModifiers();
  keyStates_[1001] = (mods & GLUT_ACTIVE_SHIFT);
}

/** @brief Handles special keyboard input (arrow keys, etc.). */
void Game::handleSpecialInput(int key, int action) {
  keyStates_[key + 1000] = (action == 1);
  
  // Track Shift modifier here too
  int mods = glutGetModifiers();
  keyStates_[1001] = (mods & GLUT_ACTIVE_SHIFT);
}

/** @brief Handles mouse click events and translates them to HUD button actions. */
void Game::handleMouse(int button, int state, int x, int y) {
  int windowWidth = glutGet(GLUT_WINDOW_WIDTH);
  int windowHeight = glutGet(GLUT_WINDOW_HEIGHT);
  int action = hud_.handleMouse(button, state, x, y, windowWidth, windowHeight, ecs_, player_, state_);
  if (action == 2) {
      resetGame();
  } else if (action == 3) {
      startNextRound();
  } else if (action == 4) {
      replayRound();
  } else if (action == 5) {
      state_ = GameState::Playing;
  }
}

/** @brief Shuts down all game systems and releases resources. */
void Game::shutdown() { 
  audioManager_.shutdown();
  ResourceManager::getInstance().clear(); 
}
