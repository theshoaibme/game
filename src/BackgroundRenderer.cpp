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
        std::cerr << "[BackgroundRenderer] Not initialized or texture is 0" << std::endl;
        return;
    }

    std::cout << "[BackgroundRenderer] Drawing background at camera pos: (" << cameraPos.x << ", " << cameraPos.y << ")" << std::endl;

    // Set shader mode to 3 (Background texture without chroma-key)
    batcher.setMode(3);

    // Apply parallax effect for depth perception
    // The parallax offset moves the background more slowly than the camera
    float parallaxOffsetX = cameraPos.x * parallaxScale_;
    float parallaxOffsetY = cameraPos.y * parallaxScale_;
    
    // Calculate appropriate background size for the viewport
    // With perspective at z=0 and camera at z=5, FOV=45 degrees
    const float PI = 3.14159265f;
    const float FOV = PI / 4.0f;  // 45 degrees
    const float CAMERA_Z = 5.0f;
    const float ASPECT_RATIO = 1280.0f / 720.0f;
    
    float viewHeight = 2.0f * CAMERA_Z * std::tan(FOV / 2.0f);
    float viewWidth = viewHeight * ASPECT_RATIO;
    
    std::cout << "[BackgroundRenderer] View dimensions: " << viewWidth << " x " << viewHeight << std::endl;
    
    // Color white for no tinting
    float bgColor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float uvRect[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    
    // Draw background quad positioned at the parallax-offset position
    // The background should be large enough to fill the screen
    math::Vec3 bgPos(parallaxOffsetX, parallaxOffsetY, 0.0f);
    batcher.draw(bgTexture_, bgPos, math::Vec2(viewWidth * 1.2f, viewHeight * 1.2f), 
                0.0f, bgColor, uvRect);
    
    std::cout << "[BackgroundRenderer] Drew background at: (" << bgPos.x << ", " << bgPos.y << ")" << std::endl;
    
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
