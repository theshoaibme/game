/**
 * @file MapManager.h
 * @brief Defines the MapManager class for handling tile-based map rendering.
 */

#pragma once

#include <vector>
#include <string>
#include "SpriteBatcher.h"
#include "CustomMath.h"
#include <GL/glut.h>

/**
 * @class MapManager
 * @brief Manages level rendering and tile interactions.
 */
class MapManager {
public:
    /**
     * @brief Initializes the manager with a tileset texture.
     * @param tileset OpenGL texture ID for the tileset.
     */
    void init(GLuint tileset);

    /** @brief Draws the map tiles using the provided batcher. */
    void draw(SpriteBatcher& batcher);

private:
    GLuint tileset_ = 0; /**< OpenGL texture ID for the active tileset. */
    
    // UVs for the tileset_pixel.png
    const math::Vec4 uvGrass = {0.0f, 0.0f, 0.25f, 0.25f}; /**< UV coordinates for grass tile. */
    const math::Vec4 uvEdge = {0.25f, 0.0f, 0.25f, 0.25f};  /**< UV coordinates for edge/wall tile. */
};
