#include "Collision.h"

#include <algorithm>
#include <cmath>

#include "Combat.h"
#include "Enemy.h"
#include "Player.h"

AABB AABB::fromPositionSize(const glm::vec3& pos, const glm::vec3& size) {
    const glm::vec3 half = size * 0.5f;
    return {pos - half, pos + half};
}

bool AABB::intersects(const AABB& other) const {
    return min.x <= other.max.x && max.x >= other.min.x &&
           min.y <= other.max.y && max.y >= other.min.y &&
           min.z <= other.max.z && max.z >= other.min.z;
}

bool AABB::containsPoint(const glm::vec3& point) const {
    return point.x >= min.x && point.x <= max.x &&
           point.y >= min.y && point.y <= max.y &&
           point.z >= min.z && point.z <= max.z;
}

CollisionManager::CollisionManager() {
    buildDebugRenderer();
}

CollisionManager::~CollisionManager() {
    if (debugVBO_ != 0) {
        glDeleteBuffers(1, &debugVBO_);
    }
    if (debugVAO_ != 0) {
        glDeleteVertexArrays(1, &debugVAO_);
    }
}

void CollisionManager::checkPlayerVsEnemies(Player& player, std::vector<Enemy>& enemies) {
    const AABB playerBox = AABB::fromPositionSize(player.getPosition() + glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.0f, 2.0f, 1.0f));
    for (Enemy& enemy : enemies) {
        if (enemy.isDead()) {
            continue;
        }

        const AABB enemyBox = AABB::fromPositionSize(enemy.getPosition() + glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.2f, 2.0f, 1.2f));
        if (playerBox.intersects(enemyBox)) {
            player.takeDamage(8.0f);
        }
    }
}

void CollisionManager::checkMissilesVsEnemies(std::vector<Missile>& missiles, std::vector<Enemy>& enemies) {
    for (Missile& missile : missiles) {
        if (!missile.active) {
            continue;
        }

        const AABB missileBox = AABB::fromPositionSize(missile.position, glm::vec3(0.3f, 0.3f, 1.0f));
        for (Enemy& enemy : enemies) {
            if (enemy.isDead()) {
                continue;
            }

            const AABB enemyBox = AABB::fromPositionSize(enemy.getPosition() + glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.2f, 2.0f, 1.2f));
            if (missileBox.intersects(enemyBox)) {
                enemy.takeDamage(30.0f);
                missile.active = false;
                break;
            }
        }
    }
}

void CollisionManager::checkBombBlast(Bomb& bomb, std::vector<Enemy>& enemies, Player& player) {
    if (!bomb.exploded) {
        return;
    }

    for (Enemy& enemy : enemies) {
        if (enemy.isDead()) {
            continue;
        }
        if (glm::distance(enemy.getPosition(), bomb.position) <= bomb.blastRadius) {
            enemy.takeDamage(55.0f);
        }
    }

    if (glm::distance(player.getPosition(), bomb.position) <= bomb.blastRadius) {
        player.takeDamage(20.0f);
    }
}

void CollisionManager::checkPlayerVsTerrain(Player& player) {
    glm::vec3 p = player.getPosition();
    p.y = std::max(0.0f, p.y);
    p.x = std::clamp(p.x, -48.0f, 48.0f);
    p.z = std::clamp(p.z, -48.0f, 48.0f);
    player.setPosition(p);
}

void CollisionManager::resolveCollision(glm::vec3& position, AABB& box, const AABB& obstacle) {
    if (!box.intersects(obstacle)) {
        return;
    }

    const glm::vec3 overlapMin = obstacle.max - box.min;
    const glm::vec3 overlapMax = box.max - obstacle.min;
    glm::vec3 push(
        (overlapMin.x < overlapMax.x) ? -overlapMin.x : overlapMax.x,
        (overlapMin.y < overlapMax.y) ? -overlapMin.y : overlapMax.y,
        (overlapMin.z < overlapMax.z) ? -overlapMin.z : overlapMax.z);

    const float ax = std::abs(push.x);
    const float ay = std::abs(push.y);
    const float az = std::abs(push.z);

    if (ax <= ay && ax <= az) {
        position.x += push.x;
    } else if (ay <= ax && ay <= az) {
        position.y += push.y;
    } else {
        position.z += push.z;
    }

    box = AABB::fromPositionSize(position, box.max - box.min);
}

void CollisionManager::drawAABB(const AABB& box, const glm::vec3& color, const glm::mat4& vp) {
    (void)color;
    (void)vp;

    const glm::vec3 mn = box.min;
    const glm::vec3 mx = box.max;

    const float verts[] = {
        mn.x, mn.y, mn.z, mx.x, mn.y, mn.z,
        mx.x, mn.y, mn.z, mx.x, mn.y, mx.z,
        mx.x, mn.y, mx.z, mn.x, mn.y, mx.z,
        mn.x, mn.y, mx.z, mn.x, mn.y, mn.z,
        mn.x, mx.y, mn.z, mx.x, mx.y, mn.z,
        mx.x, mx.y, mn.z, mx.x, mx.y, mx.z,
        mx.x, mx.y, mx.z, mn.x, mx.y, mx.z,
        mn.x, mx.y, mx.z, mn.x, mx.y, mn.z,
        mn.x, mn.y, mn.z, mn.x, mx.y, mn.z,
        mx.x, mn.y, mn.z, mx.x, mx.y, mn.z,
        mx.x, mn.y, mx.z, mx.x, mx.y, mx.z,
        mn.x, mn.y, mx.z, mn.x, mx.y, mx.z,
    };

    glBindVertexArray(debugVAO_);
    glBindBuffer(GL_ARRAY_BUFFER, debugVBO_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_DYNAMIC_DRAW);
    glDrawArrays(GL_LINES, 0, 24);
    glBindVertexArray(0);
}

void CollisionManager::buildDebugRenderer() {
    glGenVertexArrays(1, &debugVAO_);
    glGenBuffers(1, &debugVBO_);

    glBindVertexArray(debugVAO_);
    glBindBuffer(GL_ARRAY_BUFFER, debugVBO_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 24 * 3, nullptr, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glBindVertexArray(0);
}
