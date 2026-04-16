#pragma once

#include <string>
#include <unordered_map>
#include <GL/glew.h>

class ResourceManager {
public:
    static ResourceManager& getInstance();

    // Prevent copying
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    GLuint loadTexture(const std::string& filePath, const std::string& name);
    GLuint getTexture(const std::string& name);

    void loadShader(const std::string& vShaderFile, const std::string& fShaderFile, const std::string& name);
    GLuint getShader(const std::string& name);

    void clear();

private:
    ResourceManager() = default;

    std::unordered_map<std::string, GLuint> textures_;
    std::unordered_map<std::string, GLuint> shaders_;

    GLuint loadTextureFromFile(const std::string& filePath);
};
