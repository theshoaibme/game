/**
 * @file BackgroundRenderer.h
 * @brief Defines the BackgroundRenderer class for drawing multi-layered parallax backgrounds.
 */

#pragma once

#ifdef __APPLE__
#include <OpenGL/gl.h>
#else
#endif
#include <vector>
#include "CustomMath.h"
#include "SpriteBatcher.h"

/**
 * @class BackgroundRenderer
 * @brief Handles rendering of static and parallax background layers.
 */
class BackgroundRenderer {
public:
    /**
     * @brief Constructor for BackgroundRenderer.
     */
    BackgroundRenderer();

    /**
     * @brief Destructor for BackgroundRenderer.
     */
    ~BackgroundRenderer();

    /**
     * @brief Initializes the background renderer with multiple texture layers.
     * @param texturePaths List of file paths to background textures (far to near).
     * @return true if initialization was successful, false otherwise.
     */
    bool init(const std::vector<const char*>& texturePaths);

    /**
     * @brief Renders the background layers using the provided sprite batcher.
     * @param batcher Reference to the SpriteBatcher for drawing.
     * @param cameraPos Current camera position for parallax calculations.
     */
    void draw(SpriteBatcher& batcher, const math::Vec2& cameraPos);

    /**
     * @brief Sets the global parallax intensity scale.
     * @param scale Parallax scale factor (typically 0.0 to 1.0).
     */
    void setParallaxScale(float scale);

    /**
     * @brief Cleans up GPU resources used by the renderer.
     */
    void cleanup();

private:
    std::vector<GLuint> bgTextures_; /**< List of OpenGL texture IDs for background layers. */
    float parallaxScale_ = 0.5f;     /**< Intensity of the parallax effect. */
    bool initialized_ = false;       /**< Flag indicating if the renderer is initialized. */
};
