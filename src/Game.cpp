#include "Game.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

#include <glm/gtc/matrix_transform.hpp>

namespace {
float floorVertices[] = {
    -50.0f, 0.0f, -50.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
     50.0f, 0.0f, -50.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
     50.0f, 0.0f,  50.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
    -50.0f, 0.0f, -50.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
     50.0f, 0.0f,  50.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
    -50.0f, 0.0f,  50.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
};

float cubeVertices[] = {
    // positions            // normals         // uv
    -0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f, 0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f, 1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f, 1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f, 1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f, 0.0f, 0.0f,

    -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f, 0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f, 1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f, 1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f, 1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f, 0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f, 0.0f, 0.0f,

    -0.5f,  0.5f,  0.5f,   -1.0f,  0.0f,  0.0f, 1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,   -1.0f,  0.0f,  0.0f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,   -1.0f,  0.0f,  0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,   -1.0f,  0.0f,  0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,   -1.0f,  0.0f,  0.0f, 0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,   -1.0f,  0.0f,  0.0f, 1.0f, 0.0f,

     0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f, 1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  0.0f, 1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f, 0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f, 0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,    1.0f,  0.0f,  0.0f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f, 1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f, 0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f, 1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f, 1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f, 1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f, 0.0f, 1.0f,

    -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f, 0.0f, 1.0f,
     0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f, 1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f, 1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f, 1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f, 0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f, 0.0f, 1.0f,
};

std::vector<float> buildSphereVertices(int stacks, int slices) {
    std::vector<float> out;
    out.reserve(static_cast<size_t>(stacks * slices * 6 * 8));

    auto appendVertex = [&out](float x, float y, float z, float u, float v) {
        out.push_back(x);
        out.push_back(y);
        out.push_back(z);
        out.push_back(x);
        out.push_back(y);
        out.push_back(z);
        out.push_back(u);
        out.push_back(v);
    };

    for (int i = 0; i < stacks; ++i) {
        const float v0 = static_cast<float>(i) / static_cast<float>(stacks);
        const float v1 = static_cast<float>(i + 1) / static_cast<float>(stacks);
        const float p0 = glm::pi<float>() * (v0 - 0.5f);
        const float p1 = glm::pi<float>() * (v1 - 0.5f);

        const float y0 = std::sin(p0);
        const float y1 = std::sin(p1);
        const float r0 = std::cos(p0);
        const float r1 = std::cos(p1);

        for (int j = 0; j < slices; ++j) {
            const float u0 = static_cast<float>(j) / static_cast<float>(slices);
            const float u1 = static_cast<float>(j + 1) / static_cast<float>(slices);
            const float t0 = glm::two_pi<float>() * u0;
            const float t1 = glm::two_pi<float>() * u1;

            const glm::vec3 a(r0 * std::cos(t0), y0, r0 * std::sin(t0));
            const glm::vec3 b(r1 * std::cos(t0), y1, r1 * std::sin(t0));
            const glm::vec3 c(r1 * std::cos(t1), y1, r1 * std::sin(t1));
            const glm::vec3 d(r0 * std::cos(t1), y0, r0 * std::sin(t1));

            appendVertex(a.x, a.y, a.z, u0, v0);
            appendVertex(b.x, b.y, b.z, u0, v1);
            appendVertex(c.x, c.y, c.z, u1, v1);

            appendVertex(a.x, a.y, a.z, u0, v0);
            appendVertex(c.x, c.y, c.z, u1, v1);
            appendVertex(d.x, d.y, d.z, u1, v0);
        }
    }

    return out;
}
}

bool Game::init() {
    if (initialized_) {
        return true;
    }

    keyState_.fill(false);

    // Initial floor setup (for 2.5D base)
    glGenVertexArrays(1, &floorVAO_);
    glGenBuffers(1, &floorVBO_);
    glBindVertexArray(floorVAO_);
    glBindBuffer(GL_ARRAY_BUFFER, floorVBO_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(floorVertices), floorVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(6 * sizeof(float)));
    glBindVertexArray(0);

    // Load shaders via ResourceManager
    ResourceManager::getInstance().loadShader("shaders/vertex.glsl", "shaders/fragment.glsl", "world");
    ResourceManager::getInstance().loadShader("shaders/sprite_vertex.glsl", "shaders/sprite_fragment.glsl", "sprite");
    
    spriteShader_ = ResourceManager::getInstance().getShader("sprite");

    // Load initial textures (placeholders)
    whiteTexture_ = ResourceManager::getInstance().loadTexture("assets/textures/white.png", "white");
    ResourceManager::getInstance().loadTexture("assets/textures/player_idle.png", "player");
    ResourceManager::getInstance().loadTexture("assets/textures/enemy_grunt.png", "enemy");

    if (!audio_.init()) {
        std::cerr << "Audio initialization failed" << std::endl;
    }

    bgmBuffer_ = audio_.loadSound("assets/audio/bg_music.wav");
    missileBuffer_ = audio_.loadSound("assets/audio/missile_launch.wav");
    explosionBuffer_ = audio_.loadSound("assets/audio/explosion.wav");
    footstepBuffer_ = audio_.loadSound("assets/audio/footsteps.wav");
    hitBuffer_ = audio_.loadSound("assets/audio/hit_sound.wav");

    bgmSource_ = audio_.playSound(bgmBuffer_, glm::vec3(0.0f), 0.25f, true);

    camera_.setViewMode(Camera::ViewMode::ORTHO_25D);

    // ECS Setup
    playerEntity_ = ecs_.createEntity();
    entities_.push_back(playerEntity_);

    TransformComponent trans;
    trans.position = {0.0f, 0.0f};
    ecs_.addComponent(playerEntity_, trans);

    SpriteComponent sprite;
    sprite.textureName = "player";
    ecs_.addComponent(playerEntity_, sprite);

    SkeletonComponent skel;
    SkeletonSystem::setupHumanoid(skel);
    ecs_.addComponent(playerEntity_, skel);

    // Basic Animation Setup (Placeholder keys)
    // In a real project, these would be loaded from a JSON file.
    // For now, let's just make sure the systems are linked.

    spawnWave(1);
    gameState_ = GameState::PLAYING;
    initialized_ = true;
    return true;
}

void Game::update(float deltaTime) {
    if (!initialized_) {
        return;
    }

    gameTime_ += deltaTime;

    switch (gameState_) {
        case GameState::MENU:
            updateMenu(deltaTime);
            break;
        case GameState::PLAYING:
            updatePlaying(deltaTime);
            break;
        case GameState::BOSS_FIGHT:
            updateBossFight(deltaTime);
            break;
        case GameState::VICTORY:
        case GameState::GAME_OVER:
            break;
    }

    updateHUD(deltaTime);
}

void Game::render() {
    if (!initialized_) {
        return;
    }

    glClearColor(0.12f, 0.15f, 0.22f, 1.0f); // Sleek dark slate blue
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    renderWorld();
    renderEntities();
    renderParticles();
    renderHUD();
}

void Game::shutdown() {
    if (bgmSource_ != 0) {
        audio_.stopAll();
    }
    audio_.shutdown();

    if (floorVBO_ != 0) {
        glDeleteBuffers(1, &floorVBO_);
        floorVBO_ = 0;
    }
    if (floorVAO_ != 0) {
        glDeleteVertexArrays(1, &floorVAO_);
        floorVAO_ = 0;
    }
    
    ResourceManager::getInstance().clear();
    initialized_ = false;
}

void Game::handleInput(int key, int action) {
    if (key < 0 || key > GLFW_KEY_LAST) {
        return;
    }

    if (action == GLFW_PRESS) {
        keyState_[key] = true;

        if (key == GLFW_KEY_ENTER && gameState_ == GameState::MENU) {
            gameState_ = GameState::PLAYING;
        }

        if (key == GLFW_KEY_SPACE) {
            combat_.placeBomb(player_.getPosition());
            audio_.play3DSound(explosionBuffer_, player_.getPosition());
        }

        if (key == GLFW_KEY_F) {
            const glm::vec3 fireDir = glm::normalize(camera_.getPosition() - player_.getPosition()) * -1.0f;
            combat_.fireMissile(player_.getPosition() + glm::vec3(0.0f, 1.0f, 0.0f), fireDir);
            audio_.play3DSound(missileBuffer_, player_.getPosition());
        }
    } else if (action == GLFW_RELEASE) {
        keyState_[key] = false;
    }
}

void Game::handleMouse(float xOffset, float yOffset) {
    camera_.processMouse(xOffset, yOffset);
}

void Game::updateMenu(float dt) {
    (void)dt;
}

void Game::updatePlaying(float dt) {
    player_.update(dt, keyState_.data());
    
    // Sync Player class position to ECS for now (transitional)
    auto& trans = ecs_.getComponent<TransformComponent>(playerEntity_);
    trans.position = glm::vec2(player_.getPosition().x, player_.getPosition().y);

    // Update ECS Systems
    animSystem_.update(dt, ecs_, entities_);
    for (Entity e : entities_) {
        skelSystem_.update(ecs_, e);
    }

    collisions_.checkPlayerVsTerrain(player_);
    camera_.update(dt, player_.getPosition());
    audio_.updateListenerPosition(player_.getPosition(), glm::normalize(player_.getPosition() - camera_.getPosition()));

    enemies_.updateAll(dt, player_.getPosition());
    combat_.updateAll(dt, enemies_.enemies(), player_);

    collisions_.checkPlayerVsEnemies(player_, enemies_.enemies());
    collisions_.checkMissilesVsEnemies(combat_.missiles(), enemies_.enemies());

    for (Bomb& bomb : combat_.bombs()) {
        if (bomb.exploded) {
            particles_.spawnExplosion(bomb.position);
            audio_.play3DSound(explosionBuffer_, bomb.position);
        }
    }

    particles_.update(dt);

    enemies_.checkAllCollisions(combat_.missiles());
    if (enemies_.enemies().empty()) {
        onWaveClear();
    }

    if (player_.getHealth() <= 0.0f) {
        gameState_ = GameState::GAME_OVER;
    }

    const glm::vec3 vel = player_.getVelocity();
    if (std::abs(vel.x) + std::abs(vel.z) > 0.1f) {
        footstepTimer_ -= dt;
        if (footstepTimer_ <= 0.0f) {
            footstepsSource_ = audio_.playSound(footstepBuffer_, player_.getPosition(), 0.3f, false);
            footstepTimer_ = 0.35f;
        }
    }
}

void Game::updateBossFight(float dt) {
    player_.update(dt, keyState_.data());
    collisions_.checkPlayerVsTerrain(player_);
    camera_.update(dt, player_.getPosition());

    if (!boss_.active) {
        boss_.active = true;
    }

    const glm::vec3 toPlayer = player_.getPosition() - boss_.position;
    const float dist = glm::length(toPlayer);
    if (dist > 0.001f) {
        boss_.position += glm::normalize(toPlayer) * boss_.speed * dt;
    }

    if (dist < 10.0f) {
        boss_.position += glm::normalize(toPlayer) * (boss_.speed * 2.5f) * dt;
        player_.takeDamage(25.0f * dt);
    }

    boss_.missileCooldown -= dt;
    if (boss_.missileCooldown <= 0.0f) {
        fireBossVolley();
        boss_.missileCooldown = 2.0f;
    }

    combat_.updateAll(dt, enemies_.enemies(), player_);
    collisions_.checkMissilesVsEnemies(combat_.missiles(), enemies_.enemies());
    particles_.update(dt);

    if (boss_.hp <= 0.0f) {
        gameState_ = GameState::VICTORY;
    }

    if (player_.getHealth() <= 0.0f) {
        gameState_ = GameState::GAME_OVER;
    }
}

void Game::updateHUD(float dt) {
    (void)dt;
}

void Game::spawnWave(int waveNumber) {
    waveNumber_ = waveNumber;
    const int count = 3 + waveNumber;
    enemies_.spawnWave(count, glm::vec3(0.0f, 0.0f, 0.0f));
}

void Game::onWaveClear() {
    ++score_;
    if (waveNumber_ >= 3) {
        gameState_ = GameState::BOSS_FIGHT;
        boss_.active = true;
    } else {
        spawnWave(waveNumber_ + 1);
    }
}

void Game::fireBossVolley() {
    const glm::vec3 baseDir = glm::normalize(player_.getPosition() - boss_.position);
    const glm::vec3 side = glm::normalize(glm::cross(baseDir, glm::vec3(0.0f, 1.0f, 0.0f)));

    combat_.fireMissile(boss_.position + glm::vec3(0.0f, 2.0f, 0.0f), baseDir);
    combat_.fireMissile(boss_.position + glm::vec3(0.0f, 2.0f, 0.0f), glm::normalize(baseDir + side * 0.2f));
    combat_.fireMissile(boss_.position + glm::vec3(0.0f, 2.0f, 0.0f), glm::normalize(baseDir - side * 0.2f));
}

void Game::renderEntities() {
    float aspectRatio = 1280.0f / 720.0f;
    glm::mat4 projection = camera_.getProjectionMatrix(aspectRatio);
    glm::mat4 view = camera_.getViewMatrix();

    spriteRenderer_.begin(spriteShader_, projection, view);

    GLuint whiteTex = ResourceManager::getInstance().getTexture("white");
    
    for (Entity entity : entities_) {
        auto& skel = ecs_.getComponent<SkeletonComponent>(entity);
        auto& sprite = ecs_.getComponent<SpriteComponent>(entity);
        GLuint texID = ResourceManager::getInstance().getTexture(sprite.textureName);

        // Render each bone as a segment of the character texture
        // Bones: 0-Hips, 1-Torso, 2-Head, 3-LArm, 4-RArm, 5-LLeg, 6-RLeg
        for (size_t i = 0; i < skel.bones.size(); ++i) {
            const auto& bone = skel.bones[i];
            
            // Map bone index to a UV region (simplified grid mapping)
            // Head: [0.0, 0.0, 0.5, 0.5], Torso: [0.5, 0.0, 0.5, 0.5], etc.
            glm::vec4 uv(0.0f, 0.0f, 1.0f, 1.0f); // Default full texture
            if (i == 2) uv = glm::vec4(0.0f, 0.5f, 0.5f, 0.5f);      // Head
            else if (i == 1) uv = glm::vec4(0.5f, 0.5f, 0.5f, 0.5f); // Torso
            else if (i >= 3 && i <= 4) uv = glm::vec4(0.0f, 0.0f, 0.5f, 0.5f); // Arms
            else if (i >= 5 && i <= 6) uv = glm::vec4(0.5f, 0.0f, 0.5f, 0.5f); // Legs

            // Draw the "skin" quad centered on the bone's world position
            float angle = glm::radians(bone.angle);
            glm::vec2 size(bone.length * 1.5f, bone.length * 1.5f);
            spriteRenderer_.draw(texID, bone.worldPos, size, angle, sprite.color, uv);
        }

        // Optional: Draw debug bone structure on top
        /*
        for (const auto& bone : skel.bones) {
            spriteRenderer_.draw(whiteTex, bone.worldPos, glm::vec2(0.05f, 0.05f), 0.0f, glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
            if (bone.parent != -1) {
                const auto& parent = skel.bones[bone.parent];
                glm::vec2 mid = (bone.worldPos + parent.worldPos) * 0.5f;
                float dist = glm::distance(bone.worldPos, parent.worldPos);
                float ang = std::atan2(bone.worldPos.y - parent.worldPos.y, bone.worldPos.x - parent.worldPos.x);
                spriteRenderer_.draw(whiteTex, mid, glm::vec2(dist, 0.01f), ang, glm::vec4(1.0f, 1.0f, 1.0f, 0.5f));
            }
        }
        */
    }

    spriteRenderer_.end();
}

void Game::renderParticles() {
    float aspectRatio = 1280.0f / 720.0f;
    particles_.render(camera_.getProjectionMatrix(aspectRatio) * camera_.getViewMatrix());
}

void Game::renderWorld() {
    GLuint worldShader = ResourceManager::getInstance().getShader("world");
    glUseProgram(worldShader);

    float aspectRatio = 1280.0f / 720.0f;
    glm::mat4 projection = camera_.getProjectionMatrix(aspectRatio);
    glm::mat4 view = camera_.getViewMatrix();

    GLint projLoc = glGetUniformLocation(worldShader, "projection");
    GLint viewLoc = glGetUniformLocation(worldShader, "view");
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]);
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);

    glm::mat4 model(1.0f);
    GLint modLoc = glGetUniformLocation(worldShader, "model");
    glUniformMatrix4fv(modLoc, 1, GL_FALSE, &model[0][0]);

    GLint colLoc = glGetUniformLocation(worldShader, "objectColor");
    glUniform3f(colLoc, 0.20f, 0.22f, 0.25f);

    glBindVertexArray(floorVAO_);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

void Game::renderHUD() {
    // HUD logic will be implemented in Phase 8
}
