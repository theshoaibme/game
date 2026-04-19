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

class ShaderProgram {
public:
    ShaderProgram() = default;
    ~ShaderProgram();

    bool loadFromFile(const std::string& vertPath, const std::string& fragPath);
    void use() const;

    void setMat4(const std::string& name, const math::Mat4& value) const;
    void setVec3(const std::string& name, const math::Vec3& value) const;
    void setFloat(const std::string& name, float value) const;
    void setInt(const std::string& name, int value) const;

    GLuint id() const { return programId_; }

private:
    bool compileShader(GLuint shaderId, const std::string& source, const char* stageName) const;
    std::string readTextFile(const std::string& path) const;

    GLuint programId_ = 0;
};
