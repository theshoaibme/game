#pragma once

#include <vector>

#include <GL/glew.h>
#include <glm/glm.hpp>

class Player;
class Enemy;
struct Missile;
struct Bomb;

struct AABB {
    glm::vec3 min{0.0f};
    glm::vec3 max{0.0f};

    static AABB fromPositionSize(const glm::vec3& pos, const glm::vec3& size);
    bool intersects(const AABB& other) const;
    bool containsPoint(const glm::vec3& point) const;
};

class CollisionManager {
public:
    CollisionManager();
    ~CollisionManager();

    void checkPlayerVsEnemies(Player& player, std::vector<Enemy>& enemies);
    void checkMissilesVsEnemies(std::vector<Missile>& missiles, std::vector<Enemy>& enemies);
    void checkBombBlast(Bomb& bomb, std::vector<Enemy>& enemies, Player& player);
    void checkPlayerVsTerrain(Player& player);

    void resolveCollision(glm::vec3& position, AABB& box, const AABB& obstacle);
    void drawAABB(const AABB& box, const glm::vec3& color, const glm::mat4& vp);

private:
    void buildDebugRenderer();

    GLuint debugVAO_ = 0;
    GLuint debugVBO_ = 0;
};
