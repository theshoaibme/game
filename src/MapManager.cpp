/**
 * @file MapManager.cpp
 * @brief Implementation of the MapManager for tile-based rendering.
 */

#include "MapManager.h"

/** @brief Initializes the manager with a tileset texture. */
void MapManager::init(GLuint tileset) {
    tileset_ = tileset;
}

/**
 * @brief Renders the map floor using repeated tiles.
 */
void MapManager::draw(SpriteBatcher& batcher) {
    // Render a long floor made of tiles
    float tileSize = 1.0f;
    float y = -1.0f; // Ground level
    
    float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};

    for (int i = -20; i < 20; ++i) {
        float uvRect[4] = {uvGrass.x, uvGrass.y, uvGrass.z, uvGrass.w};
        
        // Use Edge UV for the ends
        if (i == -20 || i == 19) {
            uvRect[0] = uvEdge.x;
        }

        batcher.draw(tileset_, math::Vec3(i * tileSize, y, -0.1f), math::Vec2(tileSize, tileSize), 0.0f, color, uvRect);
        
        // Draw dirt layer below
        float dirtUV[4] = {0.0f, 0.25f, 0.25f, 0.25f};
        batcher.draw(tileset_, math::Vec3(i * tileSize, y - tileSize, -0.1f), math::Vec2(tileSize, tileSize), 0.0f, color, dirtUV);
    }
}
