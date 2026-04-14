#pragma once

#include <vector>

#include <GL/glew.h>
#include <glm/glm.hpp>

class Enemy;
class Player;

struct Missile {
    glm::vec3 position{0.0f};
    glm::vec3 direction{0.0f, 0.0f, -1.0f};
    glm::vec3 velocity{0.0f};
    float speed = 30.0f;
    float lifetime = 3.0f;
    bool active = false;

    void update(float dt);
    void render() const;
};

struct Bomb {
    glm::vec3 position{0.0f};
    float timer = 3.0f;
    float blastRadius = 8.0f;
    bool exploded = false;
    bool active = false;

    void update(float dt, std::vector<Enemy>& enemies, Player& player);
    void explode(std::vector<Enemy>& enemies, Player& player);
};

class CombatManager {
public:
    void fireMissile(const glm::vec3& from, const glm::vec3& direction);
    void placeBomb(const glm::vec3& position);
    void updateAll(float dt, std::vector<Enemy>& enemies, Player& player);

    std::vector<Missile>& missiles() { return missiles_; }
    std::vector<Bomb>& bombs() { return bombs_; }
    const std::vector<Missile>& missiles() const { return missiles_; }
    const std::vector<Bomb>& bombs() const { return bombs_; }

private:
    std::vector<Missile> missiles_;
    std::vector<Bomb> bombs_;
};
