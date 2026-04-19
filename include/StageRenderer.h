/**
 * @file StageRenderer.h
 * @brief Defines the StageRenderer class for rendering the main gameplay arena.
 */

#pragma once

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include "SpriteBatcher.h"
#include "CustomMath.h"

/**
 * @class StageRenderer
 * @brief Handles rendering of the static floor and environment of the stage.
 */
class StageRenderer {
public:
    /** @brief Initializes the renderer with a stage texture. */
    void init(GLuint stageTexture);
    /** @brief Draws the stage using the provided batcher. */
    void draw(SpriteBatcher& batcher);

private:
    GLuint stageTex_ = 0; /**< OpenGL texture ID for the stage art. */
};
