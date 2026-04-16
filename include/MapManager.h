#pragma once

#include <vector>
#include <string>
#include "SpriteBatcher.h"
#include "CustomMath.h"
#include <GL/glut.h>

class MapManager {
public:
    void init(GLuint tileset);
    void draw(SpriteBatcher& batcher);

private:
    GLuint tileset_ = 0;
    
    // UVs for the tileset_pixel.png
    // Row 1: Grass/Ground
    // Row 2: Stone/Wall
    const math::Vec4 uvGrass = {0.0f, 0.0f, 0.25f, 0.25f};
    const math::Vec4 uvEdge = {0.25f, 0.0f, 0.25f, 0.25f};
};
