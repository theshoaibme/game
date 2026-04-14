#pragma once

#include <string>

#include <GL/glew.h>
#include <glm/glm.hpp>

class ShaderProgram {
public:
    ShaderProgram() = default;
    ~ShaderProgram();

    bool loadFromFile(const std::string& vertPath, const std::string& fragPath);
    void use() const;

    void setMat4(const std::string& name, const glm::mat4& value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setFloat(const std::string& name, float value) const;
    void setInt(const std::string& name, int value) const;

    GLuint id() const { return programId_; }

private:
    bool compileShader(GLuint shaderId, const std::string& source, const char* stageName) const;
    std::string readTextFile(const std::string& path) const;

    GLuint programId_ = 0;
};
