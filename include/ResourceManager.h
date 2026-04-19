/**
 * @file ResourceManager.h
 * @brief Singleton class for managing OpenGL texture resources.
 */

#pragma once

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <string>
#include <unordered_map>
#include <vector>

/**
 * @class ResourceManager
 * @brief Handles loading, storage, and retrieval of textures to prevent redundant data.
 */
class ResourceManager {
public:
    /** @return Reference to the singleton instance. */
    static ResourceManager& getInstance();

    /**
     * @brief Loads a texture from a file and associates it with a name.
     * @param file Path to the texture image file.
     * @param name Unique name to identify the texture.
     * @return The OpenGL texture ID.
     */
    GLuint loadTexture(const char* file, const std::string& name);

    /**
     * @brief Retrieves a previously loaded texture by its name.
     * @param name The name associated with the texture.
     * @return The OpenGL texture ID, or 0 if not found.
     */
    GLuint getTexture(const std::string& name);
    
    /** @brief Clears all loaded textures and releases GPU memory. */
    void clear();

private:
    /** @brief Private constructor for singleton pattern. */
    ResourceManager() = default;
    
    std::unordered_map<std::string, GLuint> textures_; /**< Map of names to OpenGL texture IDs. */
};
