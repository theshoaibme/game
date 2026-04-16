#pragma once

#include <GL/glut.h>
#include "SpriteBatcher.h"
#include "CustomMath.h"

class StageRenderer {
public:
    void init(GLuint stageTexture);
    void draw(SpriteBatcher& batcher);

private:
    GLuint stageTex_ = 0;
};
