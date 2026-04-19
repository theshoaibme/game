/**
 * @file BackgroundRenderer.cpp
 * @brief Implementation of the BackgroundRenderer for parallax backgrounds.
 */

#include "../include/BackgroundRenderer.h"
#include "../include/ResourceManager.h"
#include <iostream>
#include <cmath>

/** @brief Constructor. */
BackgroundRenderer::BackgroundRenderer() 
    : parallaxScale_(0.5f), initialized_(false) {
}

/** @brief Destructor. */
BackgroundRenderer::~BackgroundRenderer() {
    cleanup();
}

/**
 * @brief Initializes the background renderer by loading multiple texture layers.
 */
bool BackgroundRenderer::init(const std::vector<const char*>& texturePaths) {
    ResourceManager& rm = ResourceManager::getInstance();
    
    for (const char* path : texturePaths) {
        std::string name = "bg_layer_" + std::to_string(bgTextures_.size());
        GLuint tex = rm.loadTexture(path, name.c_str());
        if (tex != 0) {
            bgTextures_.push_back(tex);
        } else {
            std::cerr << "[BackgroundRenderer] Failed to load layer: " << path << std::endl;
        }
    }
    
    if (bgTextures_.empty()) {
        return false;
    }
    
    std::cout << "[BackgroundRenderer] Loaded " << bgTextures_.size() << " background layers." << std::endl;
    initialized_ = true;
    return true;
}

/**
 * @brief Draws the background layers with parallax scrolling effect.
 * 
 * Each layer scrolls at a different speed relative to the camera to simulate depth.
 */
void BackgroundRenderer::draw(SpriteBatcher& batcher, const math::Vec2& cameraPos) {
    if (!initialized_ || bgTextures_.empty()) {
        return;
    }

    // Save current ViewProjection matrix to restore later
    math::Mat4 originalVP = batcher.getViewProjection();
    
    // Temporarily use Identity matrix to draw full-screen backgrounds in NDC
    batcher.setViewProjection(math::Mat4::identity());
    batcher.setMode(0);

    float bgColor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    // Draw layers from back to front
    for (size_t i = 0; i < bgTextures_.size(); ++i) {
        // Parallax effect: Shift UVs based on camera position
        // Furthest layer (i=0) moves slowest
        float parallaxFactor = 0.001f * std::pow(4.0f, (float)i); 
        float speed = (i + 1) * parallaxScale_;
        float x = -cameraPos.x * speed;
        float color[4] = {0.5f, 0.5f, 0.5f, 1.0f}; 
        float uv[4] = {x, 1.0f, 1.0f, -1.0f}; 
        
        // Draw quad that covers the entire NDC screen (-1.0 to 1.0)
        // SpriteBatcher vertices are -0.5 to 0.5, so size 2.0 fills the screen
        // Use Z near 0.9 to ensure background is behind perspective objects
        batcher.draw(bgTextures_[i], math::Vec3(0.0f, 0.0f, 0.9f - (float)i * 0.01f), 
                    math::Vec2(2.0f, 2.0f), 0.0f, color, uv);
    }

    // Restore original ViewProjection matrix for subsequent rendering
    batcher.setViewProjection(originalVP);
}

/**
 * @brief Sets the global scale factor for the parallax effect.
 */
void BackgroundRenderer::setParallaxScale(float scale) {
    parallaxScale_ = scale < 0.0f ? 0.0f : (scale > 1.0f ? 1.0f : scale);
}

/**
 * @brief Clears all background textures and resets initialization state.
 */
void BackgroundRenderer::cleanup() {
    bgTextures_.clear();
    initialized_ = false;
}
