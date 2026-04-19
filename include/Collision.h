#pragma once
#define GL_GLEXT_PROTOTYPES 1
#include <vector>

#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#else
#include <GL/gl.h>
#include <GL/glext.h>
#endif
#include "CustomMath.h"

class Player;
class Enemy;
struct Missile;
struct Bomb;

struct AABB {
    math::Vec3 min{0.0f, 0.0f, 0.0f};
    math::Vec3 max{0.0f, 0.0f, 0.0f};

    static AABB fromPositionSize(const math::Vec3& pos, const math::Vec3& size);
    bool intersects(const AABB& other) const;
    bool containsPoint(const math::Vec3& point) const;
};

class CollisionManager {
public:
    CollisionManager();
    ~CollisionManager();

    void checkPlayerVsEnemies(Player& player, std::vector<Enemy>& enemies);
    void checkMissilesVsEnemies(std::vector<Missile>& missiles, std::vector<Enemy>& enemies);
    void checkBombBlast(Bomb& bomb, std::vector<Enemy>& enemies, Player& player);
    void checkPlayerVsTerrain(Player& player);

    void resolveCollision(math::Vec3& position, AABB& box, const AABB& obstacle);
    void drawAABB(const AABB& box, const math::Vec3& color, const math::Mat4& vp);

private:
    void buildDebugRenderer();

    GLuint debugVAO_ = 0;
    GLuint debugVBO_ = 0;
};
