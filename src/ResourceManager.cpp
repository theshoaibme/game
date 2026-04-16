#include "ResourceManager.h"

#include <iostream>
#include <fstream>
#include <sstream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

ResourceManager& ResourceManager::getInstance() {
    static ResourceManager instance;
    return instance;
}

GLuint ResourceManager::loadTexture(const std::string& filePath, const std::string& name) {
    if (textures_.find(name) != textures_.end()) {
        return textures_[name];
    }
    GLuint texture = loadTextureFromFile(filePath);
    textures_[name] = texture;
    return texture;
}

GLuint ResourceManager::getTexture(const std::string& name) {
    if (textures_.find(name) != textures_.end()) {
        return textures_[name];
    }
    std::cerr << "Texture " << name << " not found!" << std::endl;
    return 0;
}

void ResourceManager::loadShader(const std::string& vShaderFile, const std::string& fShaderFile, const std::string& name) {
    // Basic shader loading logic (placeholder for actual implementation)
    // We can reuse ShaderProgram logic later or implement it here.
    // For now, let's keep it simple or assume ShaderProgram takes care of it.
}

GLuint ResourceManager::getShader(const std::string& name) {
    if (shaders_.find(name) != shaders_.end()) {
        return shaders_[name];
    }
    return 0;
}

void ResourceManager::clear() {
    for (auto iter : textures_)
        glDeleteTextures(1, &iter.second);
    for (auto iter : shaders_)
        glDeleteProgram(iter.second);
}

GLuint ResourceManager::loadTextureFromFile(const std::string& filePath) {
    GLuint textureID;
    glGenTextures(1, &textureID);

    int width, height, nrChannels;
    unsigned char* data = stbi_load(filePath.c_str(), &width, &height, &nrChannels, 0);
    if (data) {
        GLenum format = GL_RGB;
        if (nrChannels == 1)
            format = GL_RED;
        else if (nrChannels == 3)
            format = GL_RGB;
        else if (nrChannels == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    } else {
        std::cerr << "Texture failed to load at path: " << filePath << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}
