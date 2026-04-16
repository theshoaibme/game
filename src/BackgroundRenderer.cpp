#include "../include/BackgroundRenderer.h"
#include "../include/ResourceManager.h"
#include <iostream>
#include <cmath>

BackgroundRenderer::BackgroundRenderer() 
    : bgTexture_(0), parallaxScale_(0.5f), initialized_(false) {
}

BackgroundRenderer::~BackgroundRenderer() {
    cleanup();
}

bool BackgroundRenderer::init(const char* backgroundTexture) {
    ResourceManager& rm = ResourceManager::getInstance();
    bgTexture_ = rm.loadTexture(backgroundTexture, "background");
    
    if (bgTexture_ == 0) {
        std::cerr << "[BackgroundRenderer] Failed to load background texture: " << backgroundTexture << std::endl;
        return false;
    }
    
    std::cout << "[BackgroundRenderer] Successfully loaded background texture (ID: " << bgTexture_ << ")" << std::endl;
    initialized_ = true;
    return true;
}

void BackgroundRenderer::draw(SpriteBatcher& batcher, const math::Vec2& cameraPos) {
    if (!initialized_ || bgTexture_ == 0) {
        return;
    }

    // Set shader mode to 3 (Background texture without chroma-key)
    batcher.setMode(3);

    // Apply parallax effect for depth perception
    // The parallax offset moves the background more slowly than the camera
    float parallaxOffsetX = cameraPos.x * parallaxScale_;
    float parallaxOffsetY = cameraPos.y * parallaxScale_;
    
    // Calculate appropriate background size for the viewport
    // With perspective at z=0 and camera at z=34, FOV=130 degrees
    const float PI = 3.14159265f;
    const float FOV = 130.0f * (PI / 180.0f);  // 130 degrees in radians
    const float CAMERA_Z = 34.0f;
    const float ASPECT_RATIO = 16.0f / 9.0f;
    
    float viewHeight = 2.0f * CAMERA_Z * std::tan(FOV / 2.0f);
    float viewWidth = viewHeight * ASPECT_RATIO;
    
    // Color white for no tinting
    float bgColor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float uvRect[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    
    // Draw background quad positioned at the parallax-offset position
    // Size exactly matches viewport for clean 16:9 framing
    math::Vec3 bgPos(parallaxOffsetX, parallaxOffsetY, 0.0f);
    batcher.draw(bgTexture_, bgPos, math::Vec2(viewWidth, viewHeight), 
                0.0f, bgColor, uvRect);
    

    
    // Restore mode to 0 (default sprite mode)
    batcher.setMode(0);
}

void BackgroundRenderer::setParallaxScale(float scale) {
    // Clamp scale between 0.0 and 1.0
    parallaxScale_ = scale < 0.0f ? 0.0f : (scale > 1.0f ? 1.0f : scale);
}

void BackgroundRenderer::cleanup() {
    if (bgTexture_ != 0) {
        glDeleteTextures(1, &bgTexture_);
        bgTexture_ = 0;
    }
    initialized_ = false;
}
