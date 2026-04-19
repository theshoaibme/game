/**
 * @file Combat.cpp
 * @brief Implementation of the Combat system including missiles and bombs.
 */

#include "Combat.h"

#include <algorithm>
#include <cmath>

#include "Enemy.h"
#include "Player.h"

namespace {
GLuint gMissileVAO = 0;
GLuint gMissileVBO = 0;

/**
 * @brief [Internal] Lazily creates and initializes the missile mesh in OpenGL.
 */
void ensureMissileMesh() {
    if (gMissileVAO != 0) return;

    const float verts[] = {
        -0.05f, -0.05f, -0.4f,
         0.05f, -0.05f, -0.4f,
         0.05f,  0.05f, -0.4f,
        -0.05f, -0.05f, -0.4f,
         0.05f,  0.05f, -0.4f,
        -0.05f,  0.05f, -0.4f,

        -0.05f, -0.05f,  0.4f,
         0.05f,  0.05f,  0.4f,
         0.05f, -0.05f,  0.4f,
        -0.05f, -0.05f,  0.4f,
        -0.05f,  0.05f,  0.4f,
         0.05f,  0.05f,  0.4f,
    };

    glGenVertexArrays(1, &gMissileVAO);
    glGenBuffers(1, &gMissileVBO);

    glBindVertexArray(gMissileVAO);
    glBindBuffer(GL_ARRAY_BUFFER, gMissileVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glBindVertexArray(0);
}
}  // namespace

/**
 * @brief Updates the missile position and lifetime.
 */
void Missile::update(float dt) {
    if (!active) return;
    velocity = math::Vec3::normalize(direction) * speed;
    position.x += velocity.x * dt;
    position.y += velocity.y * dt;
    position.z += velocity.z * dt;
    lifetime -= dt;
    if (lifetime <= 0.0f) active = false;
}

/** @brief Renders the missile as a 3D prism. */
void Missile::render() const {
    if (!active) return;
    ensureMissileMesh();
    glBindVertexArray(gMissileVAO);
    glDrawArrays(GL_TRIANGLES, 0, 12);
    glBindVertexArray(0);
}

/**
 * @brief Updates the bomb's timer and triggers explosion on timeout.
 */
void Bomb::update(float dt, std::vector<Enemy>& enemies, Player& player) {
    if (!active || exploded) return;
    timer -= dt;
    if (timer <= 0.0f) explode(enemies, player);
}

/**
 * @brief Triggers the explosion and deals damage to entities in range.
 */
void Bomb::explode(std::vector<Enemy>& enemies, Player& player) {
    if (exploded) return;
    exploded = true;
    active = false;
    for (Enemy& enemy : enemies) {
        if (enemy.isDead()) continue;
        const float dist = math::Vec3::distance(enemy.getPosition(), position);
        if (dist <= blastRadius) {
            const float falloff = 1.0f - (dist / blastRadius);
            enemy.takeDamage(45.0f * falloff);
        }
    }
    const float playerDist = math::Vec3::distance(player.getPosition(), position);
    if (playerDist <= blastRadius) {
        const float falloff = 1.0f - (playerDist / blastRadius);
        player.takeDamage(25.0f * falloff);
    }
}

/** @brief Fires a new missile from a position in a given direction. */
void CombatManager::fireMissile(const math::Vec3& from, const math::Vec3& direction) {
    Missile missile;
    missile.position = from;
    missile.direction = math::Vec3::normalize(direction);
    missile.velocity = missile.direction * missile.speed;
    missile.lifetime = 3.0f;
    missile.active = true;
    missiles_.push_back(missile);
}

/** @brief Places a new bomb at a specific world position. */
void CombatManager::placeBomb(const math::Vec3& position) {
    Bomb bomb;
    bomb.position = position;
    bomb.timer = 3.0f;
    bomb.blastRadius = 8.0f;
    bomb.exploded = false;
    bomb.active = true;
    bombs_.push_back(bomb);
}

/** @brief Updates all active missiles and bombs. */
void CombatManager::updateAll(float dt, std::vector<Enemy>& enemies, Player& player) {
    for (Missile& missile : missiles_) missile.update(dt);
    for (Bomb& bomb : bombs_) bomb.update(dt, enemies, player);
    missiles_.erase(std::remove_if(missiles_.begin(), missiles_.end(), [](const Missile& m) { return !m.active; }), missiles_.end());
    bombs_.erase(std::remove_if(bombs_.begin(), bombs_.end(), [](const Bomb& b) { return b.exploded; }), bombs_.end());
}
