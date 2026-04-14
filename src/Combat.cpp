#include "Combat.h"

#include <algorithm>

#include <glm/geometric.hpp>

#include "Enemy.h"
#include "Player.h"

namespace {
GLuint gMissileVAO = 0;
GLuint gMissileVBO = 0;

void ensureMissileMesh() {
    if (gMissileVAO != 0) {
        return;
    }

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

void Missile::update(float dt) {
    if (!active) {
        return;
    }

    velocity = glm::normalize(direction) * speed;
    position += velocity * dt;
    lifetime -= dt;

    if (lifetime <= 0.0f) {
        active = false;
    }
}

void Missile::render() const {
    if (!active) {
        return;
    }
    ensureMissileMesh();
    glBindVertexArray(gMissileVAO);
    glDrawArrays(GL_TRIANGLES, 0, 12);
    glBindVertexArray(0);
}

void Bomb::update(float dt, std::vector<Enemy>& enemies, Player& player) {
    if (!active || exploded) {
        return;
    }

    timer -= dt;
    if (timer <= 0.0f) {
        explode(enemies, player);
    }
}

void Bomb::explode(std::vector<Enemy>& enemies, Player& player) {
    if (exploded) {
        return;
    }

    exploded = true;
    active = false;

    for (Enemy& enemy : enemies) {
        if (enemy.isDead()) {
            continue;
        }

        const float dist = glm::distance(enemy.getPosition(), position);
        if (dist <= blastRadius) {
            const float falloff = 1.0f - (dist / blastRadius);
            enemy.takeDamage(45.0f * falloff);
        }
    }

    const float playerDist = glm::distance(player.getPosition(), position);
    if (playerDist <= blastRadius) {
        const float falloff = 1.0f - (playerDist / blastRadius);
        player.takeDamage(25.0f * falloff);
    }
}

void CombatManager::fireMissile(const glm::vec3& from, const glm::vec3& direction) {
    Missile missile;
    missile.position = from;
    missile.direction = glm::normalize(direction);
    missile.velocity = missile.direction * missile.speed;
    missile.lifetime = 3.0f;
    missile.active = true;
    missiles_.push_back(missile);
}

void CombatManager::placeBomb(const glm::vec3& position) {
    Bomb bomb;
    bomb.position = position;
    bomb.timer = 3.0f;
    bomb.blastRadius = 8.0f;
    bomb.exploded = false;
    bomb.active = true;
    bombs_.push_back(bomb);
}

void CombatManager::updateAll(float dt, std::vector<Enemy>& enemies, Player& player) {
    for (Missile& missile : missiles_) {
        missile.update(dt);
    }

    for (Bomb& bomb : bombs_) {
        bomb.update(dt, enemies, player);
    }

    missiles_.erase(
        std::remove_if(missiles_.begin(), missiles_.end(), [](const Missile& m) { return !m.active; }),
        missiles_.end());

    bombs_.erase(
        std::remove_if(bombs_.begin(), bombs_.end(), [](const Bomb& b) { return b.exploded; }),
        bombs_.end());
}
