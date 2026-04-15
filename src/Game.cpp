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

    glGenVertexArrays(1, &characterCubeVAO_);
    glGenBuffers(1, &characterCubeVBO_);
    glBindVertexArray(characterCubeVAO_);
    glBindBuffer(GL_ARRAY_BUFFER, characterCubeVBO_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(6 * sizeof(float)));
    glBindVertexArray(0);

    const std::vector<float> sphereVertices = buildSphereVertices(14, 20);
    characterSphereVertexCount_ = static_cast<GLsizei>(sphereVertices.size() / 8);
    glGenVertexArrays(1, &characterSphereVAO_);
    glGenBuffers(1, &characterSphereVBO_);
    glBindVertexArray(characterSphereVAO_);
    glBindBuffer(GL_ARRAY_BUFFER, characterSphereVBO_);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(sphereVertices.size() * sizeof(float)),
                 sphereVertices.data(),
                 GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(6 * sizeof(float)));
    glBindVertexArray(0);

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
    if (characterCubeVBO_ != 0) {
        glDeleteBuffers(1, &characterCubeVBO_);
        characterCubeVBO_ = 0;
    }
    if (characterCubeVAO_ != 0) {
        glDeleteVertexArrays(1, &characterCubeVAO_);
        characterCubeVAO_ = 0;
    }
    if (characterSphereVBO_ != 0) {
        glDeleteBuffers(1, &characterSphereVBO_);
        characterSphereVBO_ = 0;
    }
    if (characterSphereVAO_ != 0) {
        glDeleteVertexArrays(1, &characterSphereVAO_);
        characterSphereVAO_ = 0;
    }
    characterSphereVertexCount_ = 0;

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

void Game::drawCharacterSegment(const glm::mat4& root,
                                const glm::vec3& a,
                                const glm::vec3& b,
                                float thickness,
                                const glm::vec3& color) {
    const glm::vec3 dir = b - a;
    const float len = glm::length(dir);
    if (len < 1e-4f || characterCubeVAO_ == 0) {
        return;
    }

    const glm::vec3 dirN = dir / len;
    const glm::vec3 up(0.0f, 1.0f, 0.0f);
    const float dotVal = glm::clamp(glm::dot(up, dirN), -1.0f, 1.0f);
    const glm::vec3 axis = glm::cross(up, dirN);

    glm::mat4 rotation(1.0f);
    const float axisLen = glm::length(axis);
    if (axisLen > 1e-4f) {
        const float angle = std::acos(dotVal);
        rotation = glm::rotate(glm::mat4(1.0f), angle, axis / axisLen);
    } else if (dotVal < 0.0f) {
        rotation = glm::rotate(glm::mat4(1.0f), glm::pi<float>(), glm::vec3(1.0f, 0.0f, 0.0f));
    }

    const glm::vec3 mid = (a + b) * 0.5f;
    glm::mat4 model = root;
    model = glm::translate(model, mid);
    model *= rotation;
    model = glm::scale(model, glm::vec3(thickness, len, thickness));

    worldShader_.setMat4("model", model);
    worldShader_.setVec3("objectColor", color);
    glBindVertexArray(characterCubeVAO_);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);

    // Rounded caps to keep the silhouette close to the 2D reference figure.
    drawCharacterSphere(root, a, thickness * 0.5f, color);
    drawCharacterSphere(root, b, thickness * 0.5f, color);
}

void Game::drawCharacterSphere(const glm::mat4& root,
                               const glm::vec3& center,
                               float radius,
                               const glm::vec3& color) {
    if (characterSphereVAO_ == 0 || characterSphereVertexCount_ <= 0) {
        return;
    }

    glm::mat4 model = root;
    model = glm::translate(model, center);
    model = glm::scale(model, glm::vec3(radius));

    worldShader_.setMat4("model", model);
    worldShader_.setVec3("objectColor", color);
    glBindVertexArray(characterSphereVAO_);
    glDrawArrays(GL_TRIANGLES, 0, characterSphereVertexCount_);
    glBindVertexArray(0);
}

void Game::renderCharacter(const glm::vec3& worldPos,
                           float phase,
                           float yawRadians,
                           const glm::vec3& frontColor,
                           const glm::vec3& backColor) {
    const float limbW = 0.055f;
    const float hipY = 0.70f;
    const float shY = 1.10f;
    const float neckY = 1.20f;
    const float headY = 1.38f;
    const float headR = 0.14f;

    const float lean = std::sin(phase * 2.0f) * 0.03f;
    const float hipX = lean;
    const float shX = lean * 0.5f;

    const float maxLegAngle = 0.65f;
    const float legL = std::sin(phase) * maxLegAngle;
    const float legR = std::sin(phase + glm::pi<float>()) * maxLegAngle;
    const float kneeBend = 0.35f;

    const float maxArmAngle = 0.50f;
    const float armL = std::sin(phase + glm::pi<float>()) * maxArmAngle;
    const float armR = std::sin(phase) * maxArmAngle;

    glm::mat4 root(1.0f);
    root = glm::translate(root, worldPos);
    root = glm::rotate(root, yawRadians, glm::vec3(0.0f, 1.0f, 0.0f));

    drawCharacterSegment(root, glm::vec3(hipX, hipY, 0.0f), glm::vec3(shX, shY, 0.0f), limbW, frontColor);
    drawCharacterSegment(root,
                         glm::vec3(shX, shY, 0.0f),
                         glm::vec3(shX, neckY, 0.0f),
                         limbW * 0.7f,
                         frontColor);
    drawCharacterSphere(root, glm::vec3(shX, headY, 0.0f), headR, frontColor);

    const float thighLen = 0.40f;
    const float shinLen = 0.35f;

    {
        const float tx = hipX + std::sin(legL) * thighLen;
        const float ty = hipY - std::cos(legL) * thighLen;

        const float kDir = (legL > 0.0f) ? -1.0f : 1.0f;
        const float kAngle = legL + kDir * kneeBend * std::fabs(std::sin(phase));
        const float fx = tx + std::sin(kAngle) * shinLen;
        const float fy = ty - std::cos(kAngle) * shinLen;

        drawCharacterSegment(root, glm::vec3(hipX, hipY, 0.0f), glm::vec3(tx, ty, 0.0f), limbW, backColor);
        drawCharacterSegment(root, glm::vec3(tx, ty, 0.0f), glm::vec3(fx, fy, 0.0f), limbW * 0.85f, backColor);
        drawCharacterSegment(root,
                             glm::vec3(fx, fy, 0.0f),
                             glm::vec3(fx + std::cos(kAngle) * 0.12f, fy - std::sin(kAngle) * 0.04f, 0.0f),
                             limbW * 0.7f,
                             backColor);
    }

    {
        const float tx = hipX + std::sin(legR) * thighLen;
        const float ty = hipY - std::cos(legR) * thighLen;

        const float kDir = (legR > 0.0f) ? -1.0f : 1.0f;
        const float kAngle = legR + kDir * kneeBend * std::fabs(std::sin(phase + glm::pi<float>()));
        const float fx = tx + std::sin(kAngle) * shinLen;
        const float fy = ty - std::cos(kAngle) * shinLen;

        drawCharacterSegment(root, glm::vec3(hipX, hipY, 0.0f), glm::vec3(tx, ty, 0.0f), limbW, frontColor);
        drawCharacterSegment(root, glm::vec3(tx, ty, 0.0f), glm::vec3(fx, fy, 0.0f), limbW * 0.85f, frontColor);
        drawCharacterSegment(root,
                             glm::vec3(fx, fy, 0.0f),
                             glm::vec3(fx + std::cos(kAngle) * 0.12f, fy - std::sin(kAngle) * 0.04f, 0.0f),
                             limbW * 0.7f,
                             frontColor);
    }

    const float shoulderW = 0.12f;
    const float upperLen = 0.32f;
    const float lowerLen = 0.28f;

    {
        const float sx = shX - shoulderW;
        const float tx = sx + std::sin(armL) * upperLen;
        const float ty = shY - std::cos(armL) * upperLen;
        const float kDir = (armL > 0.0f) ? 1.0f : -1.0f;
        const float elbowA = armL + kDir * 0.4f * std::fabs(std::sin(phase + glm::pi<float>()));
        const float ex = tx + std::sin(elbowA) * lowerLen;
        const float ey = ty - std::cos(elbowA) * lowerLen;
        drawCharacterSegment(root, glm::vec3(sx, shY, 0.0f), glm::vec3(tx, ty, 0.0f), limbW * 0.85f, backColor);
        drawCharacterSegment(root, glm::vec3(tx, ty, 0.0f), glm::vec3(ex, ey, 0.0f), limbW * 0.75f, backColor);
    }

    {
        const float sx = shX + shoulderW;
        const float tx = sx + std::sin(armR) * upperLen;
        const float ty = shY - std::cos(armR) * upperLen;
        const float kDir = (armR > 0.0f) ? 1.0f : -1.0f;
        const float elbowA = armR + kDir * 0.4f * std::fabs(std::sin(phase));
        const float ex = tx + std::sin(elbowA) * lowerLen;
        const float ey = ty - std::cos(elbowA) * lowerLen;
        drawCharacterSegment(root, glm::vec3(sx, shY, 0.0f), glm::vec3(tx, ty, 0.0f), limbW * 0.85f, frontColor);
        drawCharacterSegment(root, glm::vec3(tx, ty, 0.0f), glm::vec3(ex, ey, 0.0f), limbW * 0.75f, frontColor);
    }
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
    worldShader_.setVec3("objectColor", glm::vec3(0.28f, 0.35f, 0.30f));
    worldShader_.setMat4("model", model);
    glBindVertexArray(floorVAO_);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    const glm::vec3 playerPos = player_.getPosition();
    const glm::vec3 playerVel = player_.getVelocity();
    const float playerSpeed = std::sqrt(playerVel.x * playerVel.x + playerVel.z * playerVel.z);
    const bool playerMoving = playerSpeed > 0.1f;
    float playerYaw = 0.0f;
    if (playerMoving) {
        playerYaw = std::atan2(playerVel.x, playerVel.z);
    }
    renderCharacter(playerPos,
                    playerMoving ? gameTime_ * 6.0f : 0.0f,
                    playerYaw,
                    glm::vec3(0.10f, 0.10f, 0.10f),
                    glm::vec3(0.30f, 0.30f, 0.30f));

    int enemyIndex = 0;
    for (const Enemy& enemy : enemies_.enemies()) {
        const glm::vec3 toPlayer = playerPos - enemy.getPosition();
        float enemyYaw = 0.0f;
        if (glm::length(toPlayer) > 0.001f) {
            enemyYaw = std::atan2(toPlayer.x, toPlayer.z);
        }
        const float enemyPhase = gameTime_ * 4.5f + static_cast<float>(enemyIndex) * 0.7f;
        renderCharacter(enemy.getPosition(),
                        enemyPhase,
                        enemyYaw,
                        glm::vec3(0.10f, 0.10f, 0.10f),
                        glm::vec3(0.30f, 0.30f, 0.30f));
        ++enemyIndex;
    }

    worldShader_.setVec3("objectColor", glm::vec3(0.85f, 0.65f, 0.20f));
    for (const Missile& m : combat_.missiles()) {
        m.render();
    }

    particles_.render(projection * view);
}

void Game::renderHUD() {
    // Placeholder HUD hook: HP bar, wave number, and score are tracked in state.
    // You can replace this with your preferred text/UI renderer.
}
