/**
 * @file ShaderProgram.h
 * @brief Defines the ShaderProgram class for managing OpenGL GLSL shaders.
 */

#pragma once

#include <string>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES 1
#endif
#ifdef __APPLE__
#include <OpenGL/gl.h>
#else
#include <GL/gl.h>
#endif
#ifndef __APPLE__
#include <GL/glext.h>
#endif
#include "SpriteBatcher.h"
#include "CustomMath.h"

/**
 * @class ShaderProgram
 * @brief Handles compilation, linking, and management of OpenGL shader programs.
 */
class ShaderProgram {
public:
    /** @brief Default constructor. */
    ShaderProgram() = default;
    /** @brief Destructor that cleans up the shader program. */
    ~ShaderProgram();

    /**
     * @brief Loads and compiles shaders from the given file paths.
     * @param vertPath Path to the vertex shader source.
     * @param fragPath Path to the fragment shader source.
     * @return true if loading and compilation were successful.
     */
    bool loadFromFile(const std::string& vertPath, const std::string& fragPath);

    /** @brief Installs the program as part of current rendering state. */
    void use() const;

    /** @brief Sets a 4x4 matrix uniform in the shader. */
    void setMat4(const std::string& name, const math::Mat4& value) const;
    /** @brief Sets a 3D vector uniform in the shader. */
    void setVec3(const std::string& name, const math::Vec3& value) const;
    /** @brief Sets a float uniform in the shader. */
    void setFloat(const std::string& name, float value) const;
    /** @brief Sets an integer uniform in the shader. */
    void setInt(const std::string& name, int value) const;

    /** @return The internal OpenGL program ID. */
    GLuint id() const { return programId_; }

private:
    /** @brief Compiles an individual shader stage. */
    bool compileShader(GLuint shaderId, const std::string& source, const char* stageName) const;
    /** @brief Reads a text file into a string. */
    std::string readTextFile(const std::string& path) const;

    GLuint programId_ = 0; /**< The OpenGL ID of the linked shader program. */
};
