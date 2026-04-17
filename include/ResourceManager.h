#pragma once

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <string>
#include <unordered_map>
#include <vector>

class ResourceManager {
public:
    static ResourceManager& getInstance();

    GLuint loadTexture(const char* file, const std::string& name);
    GLuint getTexture(const std::string& name);
    
    void clear();

private:
    ResourceManager() = default;
    std::unordered_map<std::string, GLuint> textures_;
};
