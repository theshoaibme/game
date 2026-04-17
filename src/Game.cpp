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

namespace {
    HUD gHud;
}

Game::Game() : camera_(math::Vec3(0.0f, 0.5f, 34.0f)) {}
Game::~Game() {}

bool Game::init() {
    std::cout << "[GAME] Initializing High-Fidelity Engine..." << std::endl;

    LocalizationManager::getInstance().init();
    LocalizationManager::getInstance().setLanguage(LocalizationManager::Language::Bengali);
    if (!spriteRenderer_.init()) return false;
    
    ResourceManager& rm = ResourceManager::getInstance();
    rm.loadTexture("assets/textures/background/background_1.png", "background_1");
    rm.loadTexture("assets/textures/background/background_2.png", "background_2");
    rm.loadTexture("assets/textures/mountain_elements.png", "mountain_elements");
    rm.loadTexture("assets/textures/citadel_tiles.png", "citadel_tiles");
    rm.loadTexture("assets/textures/shadowstrike_pixel_peak_ui_atlas_1776348544500.png", "ui_atlas");
    rm.loadTexture("assets/textures/hero.png", "hero");
    
    // Shader Initialization
    mainShader_ = std::make_unique<ShaderProgram>();
    if (!mainShader_->loadFromFile("shaders/sprite_vertex.glsl", "shaders/sprite_fragment.glsl")) {
        std::cerr << "[ERROR] Failed to load shaders!" << std::endl;
        return false;
    }

    gHud.init(rm.getTexture("ui_atlas"));
    
    // Background Initialization (Layers)
    std::vector<const char*> bgLayers = {
        "assets/textures/background/background_1.png",
        "assets/textures/background/background_2.png"
    };
    backgroundRenderer_.init(bgLayers);
    backgroundRenderer_.setParallaxScale(0.1f);  // Slow parallax for deep background
    
    // Parallax: Layer 1 = full background image, Layer 2 = animated cloud sprites
    parallaxSystem_.init(rm.getTexture("mountain_elements"), 0);
    // Disabling parallaxSystem background to use multi-layered BackgroundRenderer instead
    parallaxSystem_.initBackground(0);
    stageRenderer_.init(rm.getTexture("citadel_tiles"));
    
    // 4. Setup Entities (100% Layout Match)
    
    // RED NINJA (Left)
    Entity playerRed = ecs_.createEntity();
    TransformComponent transRed;
    transRed.position = {-3.5f, -1.0f, 0.0f};
    ecs_.addComponent(playerRed, transRed);
    SkeletonComponent skelRed;
    SkeletonSystem::setupHumanoid(skelRed);
    ecs_.addComponent(playerRed, skelRed);
    SpriteComponent spriteRed;
    spriteRed.textureName = "hero";
    spriteRed.color[0] = 1.0f; spriteRed.color[1] = 0.4f; spriteRed.color[2] = 0.4f;
    ecs_.addComponent(playerRed, spriteRed);
    CombatComponent combatRed;
    ecs_.addComponent(playerRed, combatRed);
    entities_.push_back(playerRed);
    player_ = playerRed;

    // BLUE NINJA (Right)
    Entity playerBlue = ecs_.createEntity();
    TransformComponent transBlue;
    transBlue.position = {3.5f, -1.0f, 0.0f};
    ecs_.addComponent(playerBlue, transBlue);
    SkeletonComponent skelBlue;
    SkeletonSystem::setupHumanoid(skelBlue);
    ecs_.addComponent(playerBlue, skelBlue);
    SpriteComponent spriteBlue;
    spriteBlue.textureName = "hero";
    spriteBlue.color[0] = 0.4f; spriteBlue.color[1] = 0.6f; spriteBlue.color[2] = 1.0f;
    ecs_.addComponent(playerBlue, spriteBlue);
    CombatComponent combatBlue;
    ecs_.addComponent(playerBlue, combatBlue);
    entities_.push_back(playerBlue);

    // SMAL ROBOTS / ENEMIES (Bottom Row)
    for (int i = 0; i < 4; ++i) {
        Entity enemy = ecs_.createEntity();
        TransformComponent trans;
        trans.position = {-6.0f + (i * 4.0f), -1.5f, 0.0f};
        ecs_.addComponent(enemy, trans);
        
        SkeletonComponent skel;
        SkeletonSystem::setupHumanoid(skel); // Using humanoid skeleton as placeholder
        ecs_.addComponent(enemy, skel);
        
        SpriteComponent sprite;
        sprite.textureName = "hero"; // Using hero as placeholder
        sprite.color[0] = 0.5f; sprite.color[1] = 0.5f; sprite.color[2] = 0.5f;
        ecs_.addComponent(enemy, sprite);
        entities_.push_back(enemy);
    }
    
    std::cout << "[GAME] Scene Layout: 100% Accuracy Mode." << std::endl;
    return true;
}

void Game::update(float dt) {
    gameTime_ += dt;
    
    auto& trans = ecs_.getComponent<TransformComponent>(player_);
    math::Vec3 targetCamPos = {trans.position.x, 0.5f, 5.0f};
    camera_.setPosition({
        camera_.getPosition().x + (targetCamPos.x - camera_.getPosition().x) * 5.0f * dt,
        camera_.getPosition().y,
        camera_.getPosition().z
    });

    animSystem_.update(dt, ecs_, entities_);
    skelSystem_.update(ecs_, player_);
}

void Game::render() {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    renderWorld();
    renderHUD();
}

void Game::renderWorld() {
    mainShader_->use();
    
    math::Mat4 projection = math::Mat4::perspective(130.0f, 16.0f/9.0f, 0.1f, 100.0f);
    math::Vec3 camPos = camera_.getPosition();
    math::Mat4 view = math::Mat4::lookAt(camPos, math::Vec3(camPos.x, camPos.y, 0.0f), math::Vec3(0, 1, 0));
    
    spriteRenderer_.begin(projection * view);
    spriteRenderer_.setTime(gameTime_);
    
    // 0. Background Layer (Drawn First - Furthest Back)
    backgroundRenderer_.draw(spriteRenderer_, math::Vec2(camPos.x, camPos.y));
    
    // 1. Parallax Layers (Procedural Sky + Assets)
    parallaxSystem_.draw(spriteRenderer_, camPos);

    // 2. Playable Stage (Citadel Platforms and Pillars)
    // stageRenderer_.draw(spriteRenderer_);

    // 3. Scripted Entities
    /*
    for (Entity entity : entities_) {
        auto& skel = ecs_.getComponent<SkeletonComponent>(entity);
        auto& sprite = ecs_.getComponent<SpriteComponent>(entity);
        GLuint texID = ResourceManager::getInstance().getTexture(sprite.textureName);

        for (auto& bone : skel.bones) {
            spriteRenderer_.draw(texID, bone.worldPos, math::Vec2(bone.length, bone.length), 0.0f, sprite.color, sprite.uvRect);
        }
    }
    */
}

void Game::renderHUD() {
    // Commented out to focus on background recreation
    /*
    // Calculate Ortho Projection for UI
    math::Mat4 projection = math::Mat4::ortho(0.0f, 1.0f, 0.0f, 1.0f, -1.0f, 1.0f);
    spriteRenderer_.setViewProjection(projection); // Identity view for HUD
    
    mainShader_->use();
    spriteRenderer_.setMode(0);
    gHud.draw(spriteRenderer_, 5, 120, gameTime_);
    */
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
