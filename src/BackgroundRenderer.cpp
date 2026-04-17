#include "../include/BackgroundRenderer.h"
#include "../include/ResourceManager.h"
#include <iostream>
#include <cmath>

BackgroundRenderer::BackgroundRenderer() 
    : parallaxScale_(0.5f), initialized_(false) {
}

BackgroundRenderer::~BackgroundRenderer() {
    cleanup();
}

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

void BackgroundRenderer::draw(SpriteBatcher& batcher, const math::Vec2& cameraPos) {
    if (!initialized_ || bgTextures_.empty()) {
        return;
    }

    // Set shader mode to 3 (Background texture without chroma-key)
    batcher.setMode(3);

    // Viewport calculations for 16:9 
    const float PI = 3.14159265f;
    const float FOV = 130.0f * (PI / 180.0f);
    const float CAMERA_Z = 34.0f;
    const float ASPECT_RATIO = 16.0f / 9.0f;
    
    float bgColor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float uvRect[4] = {0.0f, 0.0f, 1.0f, 1.0f};

    // Draw layers from back to front
    for (size_t i = 0; i < bgTextures_.size(); ++i) {
        // Z-offset to prevent z-fighting and establish depth
        // Layer 0 is the backmost (more negative Z)
        float zPos = -10.0f * (float)(bgTextures_.size() - i); 
        
        // Deeper layers (lower i) should have higher layerScale (closer to 1.0)
        // to move less on screen relative to camera
        float layerScale = 1.0f - (parallaxScale_ * (float)(bgTextures_.size() - i) / (float)bgTextures_.size());
        float parallaxOffsetX = cameraPos.x * layerScale;
        float parallaxOffsetY = cameraPos.y * layerScale;
        
        // Adjust view size based on depth to ensure it fills the screen
        float viewHeightAtDepth = 2.0f * (CAMERA_Z - zPos) * std::tan(FOV / 2.0f);
        float viewWidthAtDepth = viewHeightAtDepth * ASPECT_RATIO;
        
        math::Vec3 bgPos(parallaxOffsetX, parallaxOffsetY, zPos);
        batcher.draw(bgTextures_[i], bgPos, math::Vec2(viewWidthAtDepth, viewHeightAtDepth), 
                    0.0f, bgColor, uvRect);
    }
    
    // Restore mode to 0
    batcher.setMode(0);
}

void BackgroundRenderer::setParallaxScale(float scale) {
    parallaxScale_ = scale < 0.0f ? 0.0f : (scale > 1.0f ? 1.0f : scale);
}

void BackgroundRenderer::cleanup() {
    bgTextures_.clear();
    initialized_ = false;
}
