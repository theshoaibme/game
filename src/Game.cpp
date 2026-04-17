#include "Game.h"
#include <iostream>
#ifdef __APPLE__
#include <OpenGL/gl.h>
#else
#include <GL/gl.h>
#endif
#ifdef __APPLE__
#include <OpenGL/glu.h>
#include <GLUT/glut.h>
#else
#include <GL/glu.h>
#include <GL/glut.h>
#endif
#include "Localization.h"
#include "HUD.h"
#include "Types.h"

namespace {
    HUD gHud;
}

Game::Game() : camera_(math::Vec3(0.0f, 0.5f, 34.0f)) {}
Game::~Game() {}

bool Game::init() {
    std::cout << "[GAME] Initializing High-Fidelity Engine..." << std::endl;

    LocalizationManager::getInstance().init();
    LocalizationManager::getInstance().setLanguage(LocalizationManager::Language::English);
    if (!spriteRenderer_.init()) return false;
    
    ResourceManager& rm = ResourceManager::getInstance();
    rm.loadTexture("assets/textures/background/background_1.png", "background_1");
    rm.loadTexture("assets/textures/background/background_2.png", "background_2");
    
    // Shader Initialization
    mainShader_ = std::make_unique<ShaderProgram>();
    if (!mainShader_->loadFromFile("shaders/sprite_vertex.glsl", "shaders/sprite_fragment.glsl")) {
        std::cerr << "[ERROR] Failed to load shaders!" << std::endl;
        return false;
    }

    
    
    // Background Initialization (3 Layers for Depth)
    std::vector<const char*> bgLayers = {
        "assets/textures/background/background_1.png",                     // Far
        "assets/textures/background/background_2.png",                     // Mid
    };
    backgroundRenderer_.init(bgLayers);
    backgroundRenderer_.setParallaxScale(0.15f); // Adjusted for 3 layers
    
    // Background Initialization (3 Layers for Depth)
    
    // 4. Setup Entities (Removed)
    std::cout << "[GAME] Scene Layout: Entities Removed." << std::endl;
    return true;
}

void Game::update(float dt) {
    gameTime_ += dt;
    
    // Safety check for player entity
    if (entities_.empty()) return;

    auto& trans = ecs_.getComponent<TransformComponent>(player_);
    math::Vec3 targetCamPos = {trans.position.x, 0.5f, 34.0f}; // Camera distance 34.0f as per BackgroundRenderer
    camera_.setPosition({
        camera_.getPosition().x + (targetCamPos.x - camera_.getPosition().x) * 5.0f * dt,
        camera_.getPosition().y,
        camera_.getPosition().z
    });

    animSystem_.update(dt, ecs_, entities_);
    skelSystem_.update(ecs_, player_);
}

void Game::render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Clear depth buffer for Z-index
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    renderWorld();
    renderHUD();
}

void Game::renderWorld() {
    mainShader_->use();
    
    math::Mat4 projection = math::Mat4::perspective(45.0f, 16.0f/9.0f, 0.1f, 1000.0f);
    math::Vec3 camPos = camera_.getPosition();
    math::Mat4 view = math::Mat4::lookAt(camPos, math::Vec3(camPos.x, camPos.y, 0.0f), math::Vec3(0, 1, 0));
    
    spriteRenderer_.begin(projection * view);
    spriteRenderer_.setTime(gameTime_);
    
    // 0. Background Layer (Drawn First - Furthest Back: -30, -20, -10)
    backgroundRenderer_.draw(spriteRenderer_, math::Vec2(camPos.x, camPos.y));
    
    // 3. Tools / Foreground Props (Z = 10) (Optional)
    // parallaxSystem_.draw(spriteRenderer_, camPos);
}

void Game::renderHUD() {
    // HUD Rendering Removed
}

void Game::handleInput(int key, int action) {
    if (!ecs_.hasComponent<TransformComponent>(player_)) return;
    auto& trans = ecs_.getComponent<TransformComponent>(player_);
    
    float speed = 0.5f;
    if (action == 1) { // Pressed
        if (key == 'a' || key == 'A') trans.position.x -= speed;
        if (key == 'd' || key == 'D') trans.position.x += speed;

        // Trigger Combat
        if (key == 'j' || key == 'J') {
            if (ecs_.hasComponent<CombatComponent>(player_)) {
                auto& combat = ecs_.getComponent<CombatComponent>(player_);
                if (!combat.isAttacking) {
                    combat.isAttacking = true;
                    combat.attackTimer = combat.attackDuration;
                }
            }
        }
    }
}

void Game::shutdown() {
    ResourceManager::getInstance().clear();
}
