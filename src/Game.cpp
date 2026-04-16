#include "Game.h"
#include <iostream>
#include <GL/glut.h>
#include "Localization.h"
#include "HUD.h"

namespace {
    HUD gHud;
}

Game::Game() : camera_(math::Vec3(0.0f, 0.0f, 10.0f)) {}
Game::~Game() {}

bool Game::init() {
    std::cout << "[GAME] Initializing Engine..." << std::endl;

    // 1. Initialize Localization
    LocalizationManager::getInstance().init();
    
    // 2. Initialize Renderer
    if (!spriteRenderer_.init()) {
        std::cerr << "[ERROR] SpriteBatcher failed to initialize!" << std::endl;
        return false;
    }
    
    // 3. Load Master Textures
    ResourceManager& rm = ResourceManager::getInstance();
    
    if (!rm.loadTexture("assets/textures/hero.png", "hero")) {
        std::cerr << "[ERROR] Failed to load hero.png" << std::endl;
        return false;
    }
    
    if (!rm.loadTexture("assets/textures/shadowstrike_pixel_peak_ui_atlas_1776348544500.png", "ui_atlas")) {
        std::cerr << "[WARNING] UI Atlas not found at full path, trying legacy path..." << std::endl;
        // Fallback or handle error
    }

    gHud.init(rm.getTexture("ui_atlas"));
    
    // 4. Setup Entities
    player_ = ecs_.createEntity();
    TransformComponent trans;
    trans.position = {0.0f, 0.0f, 0.0f};
    ecs_.addComponent(player_, trans);
    
    SkeletonComponent skel;
    SkeletonSystem::setupHumanoid(skel);
    ecs_.addComponent(player_, skel);
    
    SpriteComponent sprite;
    sprite.textureName = "hero";
    ecs_.addComponent(player_, sprite);

    entities_.push_back(player_);
    
    std::cout << "[GAME] Initialization Complete." << std::endl;
    return true;
}

void Game::update(float dt) {
    gameTime_ += dt;
    animSystem_.update(dt, ecs_, entities_);
    skelSystem_.update(ecs_, player_);
}

void Game::render() {
    // 1. World View
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 1280.0/720.0, 0.1, 100.0);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    math::Vec3 camPos = camera_.getPosition();
    gluLookAt(camPos.x, camPos.y, camPos.z, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    // Render Entities
    for (Entity entity : entities_) {
        auto& skel = ecs_.getComponent<SkeletonComponent>(entity);
        auto& sprite = ecs_.getComponent<SpriteComponent>(entity);
        GLuint texID = ResourceManager::getInstance().getTexture(sprite.textureName);

        for (auto& bone : skel.bones) {
            spriteRenderer_.draw(texID, bone.worldPos, math::Vec2(bone.length, bone.length), 0.0f, sprite.color, sprite.uvRect);
        }
    }

    // 2. HUD (Ortho)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, 1.0, 0.0, 1.0, -1.0, 1.0);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    gHud.draw(spriteRenderer_, 5, 120, gameTime_);
}

void Game::handleInput(int key, int action) {
    // Input mapping for GLUT
}

void Game::shutdown() {
    ResourceManager::getInstance().clear();
}
