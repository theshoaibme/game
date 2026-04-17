#pragma once

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include "SpriteBatcher.h"
#include "CustomMath.h"

class StageRenderer {
public:
    void init(GLuint stageTexture);
    void draw(SpriteBatcher& batcher);

private:
    GLuint stageTex_ = 0;
};
