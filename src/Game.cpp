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
  playerTrans.position = {6.3f, -1.55f, 0.0f}; // Increased transparent gap
  playerTrans.scale = {2.0f, 4.0f, 1.0f};       // 1:2 aspect ratio
  ecs_.addComponent(player_, playerTrans);

  SpriteComponent playerRender;
  playerRender.textureName = "hero_root";
  playerRender.uvRect[1] = 1.0f;  // Flip Y start
  playerRender.uvRect[3] = -1.0f; // Flip Y height
  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/default/hero/root.png", "hero_root");
  ecs_.addComponent(player_, playerRender);

  enemy_ = ecs_.createEntity();
  TransformComponent enemyTrans;
  enemyTrans.position = {-6.3f, -1.65f, 0.0f}; // Far Left
  enemyTrans.scale = {2.0f, 4.0f, 1.0f};       // 1:2 aspect ratio
  ecs_.addComponent(enemy_, enemyTrans);

  SpriteComponent enemyRender;
  enemyRender.textureName = "enemy_root";
  enemyRender.uvRect[1] = 1.0f;  // Flip Y start
  enemyRender.uvRect[3] = -1.0f; // Flip Y height
  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/default/enemy/root.png", "enemy_root");
  ecs_.addComponent(enemy_, enemyRender);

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

  animSystem_.update(dt, ecs_, entities_);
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

  // 0. Background Layer (Drawn First - Always at bottom)
  glDisable(GL_DEPTH_TEST);
  backgroundRenderer_.draw(spriteRenderer_, math::Vec2(camPos.x, camPos.y));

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
                           trans.rotation.z, color, sprite.uvRect);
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
    if (key == 'a' || key == 'A')
      trans.position.x -= speed;
    if (key == 'd' || key == 'D')
      trans.position.x += speed;

    // Trigger Combat
    if (key == 'j' || key == 'J') {
      if (ecs_.hasComponent<CombatComponent>(player_)) {
        auto &combat = ecs_.getComponent<CombatComponent>(player_);
        if (!combat.isAttacking) {
          combat.isAttacking = true;
          combat.attackTimer = combat.attackDuration;
        }
      }
    }
  }
}

void Game::shutdown() { ResourceManager::getInstance().clear(); }
