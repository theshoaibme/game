#include "Game.h"

#include <algorithm>
#include <cmath>
#include <iostream>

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
}

bool Game::init() {
    if (initialized_) {
        return true;
    }

    keyState_.fill(false);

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

    glGenTextures(1, &whiteTexture_);
    glBindTexture(GL_TEXTURE_2D, whiteTexture_);
    const unsigned char pixel[] = {255, 255, 255, 255};
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    if (!worldShader_.loadFromFile("shaders/vertex.glsl", "shaders/fragment.glsl")) {
        std::cerr << "Failed to load shaders" << std::endl;
        return false;
    }

    if (!audio_.init()) {
        std::cerr << "Audio initialization failed" << std::endl;
    }

    bgmBuffer_ = audio_.loadSound("assets/audio/bg_music.wav");
    missileBuffer_ = audio_.loadSound("assets/audio/missile_launch.wav");
    explosionBuffer_ = audio_.loadSound("assets/audio/explosion.wav");
    footstepBuffer_ = audio_.loadSound("assets/audio/footsteps.wav");
    hitBuffer_ = audio_.loadSound("assets/audio/hit_sound.wav");

    bgmSource_ = audio_.playSound(bgmBuffer_, glm::vec3(0.0f), 0.25f, true);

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

    glClearColor(0.09f, 0.12f, 0.18f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    renderWorld();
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
    if (whiteTexture_ != 0) {
        glDeleteTextures(1, &whiteTexture_);
        whiteTexture_ = 0;
    }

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

void Game::renderWorld() {
    worldShader_.use();

    const glm::mat4 projection = glm::perspective(glm::radians(60.0f), 1280.0f / 720.0f, 0.1f, 200.0f);
    const glm::mat4 view = camera_.getViewMatrix();

    worldShader_.setMat4("projection", projection);
    worldShader_.setMat4("view", view);
    worldShader_.setVec3("viewPos", camera_.getPosition());

    worldShader_.setVec3("dirLight.direction", glm::vec3(-0.3f, -1.0f, -0.2f));
    worldShader_.setVec3("dirLight.ambient", glm::vec3(0.2f));
    worldShader_.setVec3("dirLight.diffuse", glm::vec3(0.6f));
    worldShader_.setVec3("dirLight.specular", glm::vec3(0.5f));

    worldShader_.setInt("numPointLights", 1);
    worldShader_.setVec3("pointLights[0].position", glm::vec3(0.0f, 5.0f, 0.0f));
    worldShader_.setVec3("pointLights[0].ambient", glm::vec3(0.1f, 0.08f, 0.05f));
    worldShader_.setVec3("pointLights[0].diffuse", glm::vec3(0.9f, 0.6f, 0.3f));
    worldShader_.setVec3("pointLights[0].specular", glm::vec3(1.0f));
    worldShader_.setFloat("pointLights[0].constant", 1.0f);
    worldShader_.setFloat("pointLights[0].linear", 0.09f);
    worldShader_.setFloat("pointLights[0].quadratic", 0.032f);

    worldShader_.setVec3("flashLight.position", particles_.getFlashPosition());
    worldShader_.setFloat("flashLight.intensity", particles_.getFlashIntensity());
    worldShader_.setFloat("flashLight.decay", 8.0f);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, whiteTexture_);
    worldShader_.setInt("diffuseTex", 0);

    glm::mat4 model(1.0f);
    worldShader_.setMat4("model", model);
    glBindVertexArray(floorVAO_);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    for (const Enemy& enemy : enemies_.enemies()) {
        (void)enemy;
    }

    for (const Missile& m : combat_.missiles()) {
        m.render();
    }

    particles_.render(projection * view);
}

void Game::renderHUD() {
    // Placeholder HUD hook: HP bar, wave number, and score are tracked in state.
    // You can replace this with your preferred text/UI renderer.
}
