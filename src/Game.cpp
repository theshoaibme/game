#include "Game.h"
#include <iostream>
#ifdef __APPLE__
#include <OpenGL/gl.h>
#else
#include <GL/gl.h>
#endif
#ifdef __APPLE__
#include <GLUT/glut.h>
#include <OpenGL/glu.h>
#else
#include <GL/glu.h>
#include <GL/glut.h>
#endif
#include "HUD.h"
#include "Localization.h"
#include "Types.h"

namespace {
HUD gHud;
}

Game::Game() : camera_(math::Vec3(0.0f, 0.5f, 34.0f)) {}
Game::~Game() {}

bool Game::init() {
  std::cout << "[GAME] Initializing High-Fidelity Engine..." << std::endl;

  LocalizationManager::getInstance().init();
  LocalizationManager::getInstance().setLanguage(
      LocalizationManager::Language::English);
  if (!spriteRenderer_.init())
    return false;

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
  playerTrans.position = {6.3f, -1.95f, 0.0f}; // Grounded at -3.45 with 3.0h
  playerTrans.scale = {1.5f, 3.0f, 1.0f};       // Reduced size
  ecs_.addComponent(player_, playerTrans);

  SpriteComponent playerRender;
  playerRender.textureName = "hero_root";
  playerRender.uvRect[1] = 1.0f;  // Flip Y start
  playerRender.uvRect[3] = -1.0f; // Flip Y height
  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/default/hero/root.png", "hero_root");
  ecs_.addComponent(player_, playerRender);

  DirectionComponent playerDir;
  playerDir.direction = Direction::Left; // Hero on right side should face Left initially
  ecs_.addComponent(player_, playerDir);

  CombatComponent playerCombat;
  ecs_.addComponent(player_, playerCombat);

  VelocityComponent playerVel;
  ecs_.addComponent(player_, playerVel);

  enemy_ = ecs_.createEntity();
  TransformComponent enemyTrans;
  enemyTrans.position = {-6.3f, -1.95f, 0.0f}; // Far Left
  enemyTrans.scale = {1.5f, 3.0f, 1.0f};       // Reduced size
  ecs_.addComponent(enemy_, enemyTrans);

  SpriteComponent enemyRender;
  enemyRender.textureName = "enemy_root";
  enemyRender.uvRect[1] = 1.0f;  // Flip Y start
  enemyRender.uvRect[3] = -1.0f; // Flip Y height
  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/default/enemy/root.png", "enemy_root");
  ecs_.addComponent(enemy_, enemyRender);

  DirectionComponent enemyDir;
  enemyDir.direction = Direction::Right; // Enemy on left side should face Right initially
  ecs_.addComponent(enemy_, enemyDir);

  AIComponent enemyAI;
  enemyAI.state = AIState::Chase;
  enemyAI.attackRange = 1.8f;
  ecs_.addComponent(enemy_, enemyAI);

  CombatComponent enemyCombat;
  ecs_.addComponent(enemy_, enemyCombat);

  VelocityComponent enemyVel;
  ecs_.addComponent(enemy_, enemyVel);

  // Load Jump Textures (3 Frames each)
  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/jump/hero/frame_1.png", "hero_jump_1");
  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/jump/hero/frame_2.png", "hero_jump_2");
  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/jump/hero/frame_3.png", "hero_jump_3");

  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/jump/enemy/frame_1.png", "enemy_jump_1");
  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/jump/enemy/frame_2.png", "enemy_jump_2");
  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/jump/enemy/frame_3.png", "enemy_jump_3");

  // Load Kick Textures
  for (int i = 1; i <= 5; ++i) {
    ResourceManager::getInstance().loadTexture(
        ("assets/textures/character/kick/hero/frame_" + std::to_string(i) + ".png").c_str(),
        "hero_kick_" + std::to_string(i));
    ResourceManager::getInstance().loadTexture(
        ("assets/textures/character/kick/enemy/frame_" + std::to_string(i) + ".png").c_str(),
        "enemy_kick_" + std::to_string(i));
  }

  return true;
}

void Game::update(float dt) {
  gameTime_ += dt;

  // Camera Midpoint Tracking
  if (ecs_.hasComponent<TransformComponent>(player_) &&
      ecs_.hasComponent<TransformComponent>(enemy_)) {
    auto &pTrans = ecs_.getComponent<TransformComponent>(player_);
    auto &eTrans = ecs_.getComponent<TransformComponent>(enemy_);
    float targetX = (pTrans.position.x + eTrans.position.x) * 0.5f;

    camera_.setPosition({camera_.getPosition().x +
                             (targetX - camera_.getPosition().x) * 2.0f * dt,
                         camera_.getPosition().y, 10.0f});
  }

  // Physics / Gravity System
  const float gravity = 25.0f;
  const float groundY = -3.48f; // Raised ground level for more padding

  for (Entity i = 0; i < MAX_ENTITIES; ++i) {
    if (ecs_.hasComponent<TransformComponent>(i) &&
        ecs_.hasComponent<VelocityComponent>(i)) {
      auto &trans = ecs_.getComponent<TransformComponent>(i);
      auto &vel = ecs_.getComponent<VelocityComponent>(i);

      // Apply Gravity
      if (!vel.isGrounded) {
        vel.velocity.y -= gravity * dt;
      }

      // Update Position
      trans.position.y += vel.velocity.y * dt;

      // Ground Check
      float feetY = trans.position.y - (trans.scale.y * 0.5f);
      if (feetY <= groundY) {
        trans.position.y = groundY + (trans.scale.y * 0.5f);
        vel.velocity.y = 0.0f;
        vel.isGrounded = true;
      } else {
        vel.isGrounded = false;
      }

      // Update Texture based on State
      if (ecs_.hasComponent<SpriteComponent>(i)) {
        auto &sprite = ecs_.getComponent<SpriteComponent>(i);
        
        bool isAttacking = false;
        if (ecs_.hasComponent<CombatComponent>(i)) {
            isAttacking = ecs_.getComponent<CombatComponent>(i).isAttacking;
        }

        if (!isAttacking) {
            if (i == player_) {
              if (vel.isGrounded) {
                sprite.textureName = "hero_root";
              } else {
                // 3-Frame Jump Logic based on Velocity
                if (vel.velocity.y > 5.0f)
                  sprite.textureName = "hero_jump_1";
                else if (vel.velocity.y < -5.0f)
                  sprite.textureName = "hero_jump_3";
                else
                  sprite.textureName = "hero_jump_2";
              }
            } else if (i == enemy_) {
              if (vel.isGrounded) {
                sprite.textureName = "enemy_root";
              } else {
                if (vel.velocity.y > 5.0f)
                  sprite.textureName = "enemy_jump_1";
                else if (vel.velocity.y < -5.0f)
                  sprite.textureName = "enemy_jump_3";
                else
                  sprite.textureName = "enemy_jump_2";
              }
            }
        }
      }
    }
  }

  animSystem_.update(dt, ecs_, entities_);
  orientSystem_.update(ecs_, entities_);
  aiSystem_.update(dt, ecs_, entities_, player_);
}

void Game::render() {
  glClear(GL_COLOR_BUFFER_BIT |
          GL_DEPTH_BUFFER_BIT); // Clear depth buffer for Z-index
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  renderWorld();
  renderHUD();
}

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

      float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};
      GLuint tex =
          ResourceManager::getInstance().getTexture(sprite.textureName);
      spriteRenderer_.draw(tex, trans.position,
                           math::Vec2(trans.scale.x, trans.scale.y),
                           trans.rotation.z, color, sprite.uvRect, sprite.flipX);
    }
  }

  glEnable(GL_DEPTH_TEST);
}

void Game::renderHUD() {
  // HUD Rendering Removed
}

void Game::handleInput(int key, int action) {
  if (!ecs_.hasComponent<TransformComponent>(player_))
    return;
  auto &trans = ecs_.getComponent<TransformComponent>(player_);

  float speed = 0.5f;
  if (action == 1) { // Pressed
    if (key == 'a' || key == 'A') {
      trans.position.x -= speed;
      if (ecs_.hasComponent<DirectionComponent>(player_)) {
        ecs_.getComponent<DirectionComponent>(player_).direction = Direction::Left;
      }
    }
    if (key == 'd' || key == 'D') {
      trans.position.x += speed;
      if (ecs_.hasComponent<DirectionComponent>(player_)) {
        ecs_.getComponent<DirectionComponent>(player_).direction = Direction::Right;
      }
    }

    // Jump
    if (key == 32) { // Space
      if (ecs_.hasComponent<VelocityComponent>(player_)) {
        auto &vel = ecs_.getComponent<VelocityComponent>(player_);
        if (vel.isGrounded) {
          vel.velocity.y = 12.0f;
          vel.isGrounded = false;
        }
      }
      if (ecs_.hasComponent<VelocityComponent>(enemy_)) {
        auto &vel = ecs_.getComponent<VelocityComponent>(enemy_);
        if (vel.isGrounded) {
          vel.velocity.y = 12.0f;
          vel.isGrounded = false;
        }
      }
    }
  }
}

void Game::handleSpecialInput(int key, int action) {
  if (!ecs_.hasComponent<TransformComponent>(player_))
    return;
  auto &trans = ecs_.getComponent<TransformComponent>(player_);
  float speed = 0.5f;

  if (action == 1) { // Pressed
    if (key == GLUT_KEY_LEFT) {
      trans.position.x -= speed;
      if (ecs_.hasComponent<DirectionComponent>(player_)) {
        ecs_.getComponent<DirectionComponent>(player_).direction = Direction::Left;
      }
    }
    if (key == GLUT_KEY_RIGHT) {
      trans.position.x += speed;
      if (ecs_.hasComponent<DirectionComponent>(player_)) {
        ecs_.getComponent<DirectionComponent>(player_).direction = Direction::Right;
      }
    }
  }
}

void Game::shutdown() { ResourceManager::getInstance().clear(); }
