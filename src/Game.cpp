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
  playerTrans.position = {11.0f, -8.5f, 0.0f}; // Further Right, Grounded at -13.0 with 9.0h
  playerTrans.scale = {4.5f, 9.0f, 1.0f};       // Increased size
  ecs_.addComponent(player_, playerTrans);

  SpriteComponent playerRender;
  playerRender.textureName = "hero_root";
  playerRender.uvRect[1] = 1.0f;  // Flip Y start
  playerRender.uvRect[3] = -1.0f; // Flip Y height
  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/default/hero/root.png", "hero_root");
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
  ResourceManager::getInstance().loadTexture(
      "assets/textures/character/default/enemy/root.png", "enemy_root");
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
  ecs_.addComponent(enemy_, enemyHealth);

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
        ("assets/textures/character/kick/hero/frame_" + std::to_string(i) +
         ".png")
            .c_str(),
        "hero_kick_" + std::to_string(i));
    ResourceManager::getInstance().loadTexture(
        ("assets/textures/character/kick/enemy/frame_" + std::to_string(i) +
         ".png")
            .c_str(),
        "enemy_kick_" + std::to_string(i));
  }

  entities_.push_back(player_);
  entities_.push_back(enemy_);

  return true;
}

void Game::update(float dt) {
  gameTime_ += dt;

  // Fixed Camera at Center (Hero starts on Right, Enemy on Left)
  camera_.setPosition({0.0f, camera_.getPosition().y, 34.0f});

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

        if (isAttacking) {
          auto &combat = ecs_.getComponent<CombatComponent>(i);
          float progress = 1.0f - (combat.attackTimer / combat.attackDuration);
          int frame = (int)(progress * 5.0f);
          if (frame > 4) frame = 4;
          if (frame < 1) frame = 0;

          if (i == player_) {
            sprite.textureName = "hero_kick_" + std::to_string(frame + 1);
          } else if (i == enemy_) {
            sprite.textureName = "enemy_kick_" + std::to_string(frame + 1);
          }
        } else {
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

  // --- REAL-LIFE PLAYER CONTROLS ---
  if (ecs_.hasComponent<HealthComponent>(player_) && 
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

    if (moveX != 0.0f) {
      pTrans.position.x += moveX * speed * dt;
      // Boundary check
      if (pTrans.position.x > 38.0f) pTrans.position.x = 38.0f;
      if (pTrans.position.x < -38.0f) pTrans.position.x = -38.0f;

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

        // Damage calculation (One button for all attacks)
        if (ecs_.hasComponent<TransformComponent>(enemy_) && 
            ecs_.hasComponent<HealthComponent>(enemy_)) {
          auto &eTrans = ecs_.getComponent<TransformComponent>(enemy_);
          auto &eHealth = ecs_.getComponent<HealthComponent>(enemy_);
          
          float dist = std::abs(pTrans.position.x - eTrans.position.x);
          if (dist < 4.5f && eHealth.isAlive) {
            eHealth.currentHealth -= 15.0f;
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

void Game::render() {
  glClear(GL_COLOR_BUFFER_BIT |
          GL_DEPTH_BUFFER_BIT); // Clear depth buffer for Z-index
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  renderWorld();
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

      float* color = sprite.color;
      GLuint tex =
          ResourceManager::getInstance().getTexture(sprite.textureName);
      spriteRenderer_.draw(
          tex, trans.position, math::Vec2(trans.scale.x, trans.scale.y),
          trans.rotation.z, color, sprite.uvRect, sprite.flipX);
    }
  }

  // 2. Health Bars
  spriteRenderer_.setMode(1); // Flat color mode
  for (Entity i = 0; i < MAX_ENTITIES; ++i) {
    if (ecs_.hasComponent<TransformComponent>(i) &&
        ecs_.hasComponent<HealthComponent>(i)) {
      auto &trans = ecs_.getComponent<TransformComponent>(i);
      auto &health = ecs_.getComponent<HealthComponent>(i);

      if (!health.isAlive) continue;

      float healthPercent = health.currentHealth / health.maxHealth;
      float barWidth = 2.5f; // Reduced width

      // Bar position: above head
      math::Vec3 barPos = trans.position;
      barPos.y += trans.scale.y * 0.55f;
      barPos.z += 0.1f; // Slightly in front

      // Background (Dark)
      float dark[4] = {0.1f, 0.1f, 0.1f, 0.8f};
      float fullUV[4] = {0.0f, 0.0f, 1.0f, 1.0f};
      spriteRenderer_.draw(0, barPos, math::Vec2(barWidth, 0.3f), 0.0f, dark,
                           fullUV, false);

      // Foreground (Green to Red Gradient)
      float redVal = 1.0f - healthPercent;
      float greenVal = healthPercent;
      float fgColor[4] = {redVal, greenVal, 0.0f, 1.0f};
      
      math::Vec3 fgPos = barPos;
      fgPos.x -= (1.0f - healthPercent) * (barWidth * 0.5f); // Shift to keep left-aligned
      spriteRenderer_.draw(0, fgPos, math::Vec2(barWidth * healthPercent, 0.3f),
                           0.0f, fgColor, fullUV, false);
    }
  }
  spriteRenderer_.setMode(0); // Back to texture mode
  spriteRenderer_.end();

  glEnable(GL_DEPTH_TEST);
  
  // Render HUD last
  renderHUD();
}

void Game::renderHUD() {
  glUseProgram(0);
  glDisable(GL_DEPTH_TEST);
  glDisable(GL_LIGHTING);

  bool playerAlive = true;
  bool enemyAlive = true;

  if (ecs_.hasComponent<HealthComponent>(player_)) {
    playerAlive = ecs_.getComponent<HealthComponent>(player_).isAlive;
  }
  if (ecs_.hasComponent<HealthComponent>(enemy_)) {
    enemyAlive = ecs_.getComponent<HealthComponent>(enemy_).isAlive;
  }

  if (!enemyAlive || !playerAlive) {
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, 1280, 0, 720, -1, 1);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glColor3f(1.0f, 1.0f, 1.0f);
    // Center roughly
    std::string msg = !enemyAlive ? "YOU WIN" : "GAME OVER";
    glRasterPos2i(640 - (msg.length() * 5), 360);
    for (char c : msg) {
      glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    
    glEnable(GL_TEXTURE_2D);
  }

  // --- ATTACK BUTTONS (RIGHT SIDE) ---
  if (playerAlive) {
    glDisable(GL_TEXTURE_2D);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, 1280, 0, 720, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    std::string attacks[] = {"KICK", "PUNCH", "KNIFE", "GUN"};
    float iconColors[][3] = {
        {0.6f, 0.3f, 0.1f}, // Boot (Brown)
        {0.9f, 0.7f, 0.5f}, // Fist (Flesh)
        {0.7f, 0.8f, 0.9f}, // Knife (Steel)
        {0.3f, 0.3f, 0.3f}  // Gun (Gray)
    };
    int activeIdx = (int)ecs_.getComponent<CombatComponent>(player_).activeAttack;

    for (int j = 0; j < 4; ++j) {
      int bx = 1150;
      int by = 620 - (j * 60);

      // Button Border/BG
      if (activeIdx == j) glColor3f(1.0f, 1.0f, 0.0f); // Yellow highlight
      else glColor3f(0.15f, 0.15f, 0.15f); // Dark background
      
      glBegin(GL_QUADS);
      glVertex2i(bx, by);
      glVertex2i(bx + 100, by);
      glVertex2i(bx + 100, by + 50);
      glVertex2i(bx, by + 50);
      glEnd();

      // Icon placeholder
      glColor3fv(iconColors[j]);
      glBegin(GL_QUADS);
      glVertex2i(bx + 5, by + 5);
      glVertex2i(bx + 45, by + 5);
      glVertex2i(bx + 45, by + 45);
      glVertex2i(bx + 5, by + 45);
      glEnd();

      // Label
      glColor3f(1.0f, 1.0f, 1.0f);
      glRasterPos2i(bx + 50, by + 20);
      for (char c : attacks[j]) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_TEXTURE_2D);
  }

  // --- BOTTOM INSTRUCTIONS ---

  // --- BOTTOM INSTRUCTIONS ---
  if (playerAlive) {
    glDisable(GL_TEXTURE_2D);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, 1280, 0, 720, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glColor3f(0.8f, 0.8f, 0.8f); // Light gray
    std::string inst = "WASD: MOVE | SHIFT: RUN | F/J: ATTACK | 1-4: SELECT ATTACK";
    // Centering: roughly (1280 - (length * 7)) / 2
    glRasterPos2i(420, 25); 
    for (char c : inst) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_TEXTURE_2D);
  }
  glEnable(GL_DEPTH_TEST);
}

void Game::handleInput(int key, int action) {
  keyStates_[key] = (action == 1);
  
  // Track Shift modifier
  int mods = glutGetModifiers();
  keyStates_[1001] = (mods & GLUT_ACTIVE_SHIFT);
}

void Game::handleSpecialInput(int key, int action) {
  keyStates_[key + 1000] = (action == 1);
  
  // Track Shift modifier here too
  int mods = glutGetModifiers();
  keyStates_[1001] = (mods & GLUT_ACTIVE_SHIFT);
}

void Game::handleMouse(int button, int state, int x, int y) {
  if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
    int hudY = 720 - y;
    if (x >= 1150 && x <= 1250) {
      if (hudY >= 620 && hudY <= 670) ecs_.getComponent<CombatComponent>(player_).activeAttack = AttackType::Kick;
      else if (hudY >= 560 && hudY <= 610) ecs_.getComponent<CombatComponent>(player_).activeAttack = AttackType::Punch;
      else if (hudY >= 500 && hudY <= 550) ecs_.getComponent<CombatComponent>(player_).activeAttack = AttackType::Knife;
      else if (hudY >= 440 && hudY <= 490) ecs_.getComponent<CombatComponent>(player_).activeAttack = AttackType::Gun;
    }
  }
}

void Game::shutdown() { ResourceManager::getInstance().clear(); }
