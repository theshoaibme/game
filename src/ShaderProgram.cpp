#include "ShaderProgram.h"

#include <fstream>
#include <iostream>
#include <sstream>

#include <GL/gl.h>
#include <GL/glext.h>

ShaderProgram::~ShaderProgram() {
    if (programId_ != 0) {
        glDeleteProgram(programId_);
    }
}

bool ShaderProgram::loadFromFile(const std::string& vertPath, const std::string& fragPath) {
    const std::string vertSrc = readTextFile(vertPath);
    const std::string fragSrc = readTextFile(fragPath);
    if (vertSrc.empty() || fragSrc.empty()) {
        return false;
    }

    const GLuint vertShader = glCreateShader(GL_VERTEX_SHADER);
    const GLuint fragShader = glCreateShader(GL_FRAGMENT_SHADER);

    if (!compileShader(vertShader, vertSrc, "vertex") || !compileShader(fragShader, fragSrc, "fragment")) {
        glDeleteShader(vertShader);
        glDeleteShader(fragShader);
        return false;
    }

    programId_ = glCreateProgram();
    glAttachShader(programId_, vertShader);
    glAttachShader(programId_, fragShader);
    glLinkProgram(programId_);

    GLint linked = GL_FALSE;
    glGetProgramiv(programId_, GL_LINK_STATUS, &linked);
    if (linked != GL_TRUE) {
        char log[1024] = {};
        glGetProgramInfoLog(programId_, sizeof(log), nullptr, log);
        std::cerr << "Shader link error: " << log << std::endl;
        glDeleteShader(vertShader);
        glDeleteShader(fragShader);
        return false;
    }

    glDeleteShader(vertShader);
    glDeleteShader(fragShader);
    return true;
}

void ShaderProgram::use() const {
    glUseProgram(programId_);
}

void ShaderProgram::setMat4(const std::string& name, const math::Mat4& value) const {
    glUniformMatrix4fv(glGetUniformLocation(programId_, name.c_str()), 1, GL_FALSE, value.m);
}

void ShaderProgram::setVec3(const std::string& name, const math::Vec3& value) const {
    float v[3] = {value.x, value.y, value.z};
    glUniform3fv(glGetUniformLocation(programId_, name.c_str()), 1, v);
}

void ShaderProgram::setFloat(const std::string& name, float value) const {
    glUniform1f(glGetUniformLocation(programId_, name.c_str()), value);
}

void ShaderProgram::setInt(const std::string& name, int value) const {
    glUniform1i(glGetUniformLocation(programId_, name.c_str()), value);
}

bool ShaderProgram::compileShader(GLuint shaderId, const std::string& source, const char* stageName) const {
    const char* src = source.c_str();
    glShaderSource(shaderId, 1, &src, nullptr);
    glCompileShader(shaderId);

    GLint compiled = GL_FALSE;
    glGetShaderiv(shaderId, GL_COMPILE_STATUS, &compiled);
    if (compiled != GL_TRUE) {
        char log[1024] = {};
        glGetShaderInfoLog(shaderId, sizeof(log), nullptr, log);
        std::cerr << "Shader compile error (" << stageName << "): " << log << std::endl;
        return false;
    }
    return true;
}

std::string ShaderProgram::readTextFile(const std::string& path) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Could not open shader file: " << path << std::endl;
        return {};
    }

    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}
