/**
 * @file ResourceManager.cpp
 * @brief Implementation of the singleton resource management system.
 */

#include "ResourceManager.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <iostream>

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#endif

/** @return The global ResourceManager instance. */
ResourceManager& ResourceManager::getInstance() {
    static ResourceManager instance;
    return instance;
}

/**
 * @brief Loads a texture from file and registers it under a name.
 * 
 * @param file Path to the image file.
 * @param name Unique identifier for the texture.
 * @return The OpenGL texture handle.
 */
GLuint ResourceManager::loadTexture(const char* file, const std::string& name) {
    int width, height, nrChannels;
    unsigned char* data = stbi_load(file, &width, &height, &nrChannels, 0);
    
    if (!data) {
        std::cerr << "Failed to load texture: " << file << std::endl;
        return 0;
    }

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    // Setup parameters for legacy GL
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    GLenum format = GL_RGB;
    if (nrChannels == 4) format = GL_RGBA;

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    
    stbi_image_free(data);
    textures_[name] = texture;
    return texture;
}

/** @return The texture handle associated with a name, or 0 if not found. */
GLuint ResourceManager::getTexture(const std::string& name) {
    if (textures_.find(name) == textures_.end()) {
        std::cerr << "TEXTURE NOT FOUND: " << name << std::endl;
        return 0;
    }
    return textures_[name];
}

/** @brief Deletes all loaded textures and clears the registry. */
void ResourceManager::clear() {
    for (auto const& [name, tex] : textures_) {
        glDeleteTextures(1, &tex);
    }
    textures_.clear();
}
