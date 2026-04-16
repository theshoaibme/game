#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <GL/glew.h>

struct SpriteVertex {
    glm::vec2 position;
    glm::vec2 uv;
    glm::vec4 color;
};

class SpriteBatcher {
public:
    SpriteBatcher();
    ~SpriteBatcher();

    void begin(GLuint shaderProgram, const glm::mat4& projection, const glm::mat4& view);
    void end();

    void draw(GLuint textureID, 
              const glm::vec2& position, 
              const glm::vec2& size, 
              float rotation, 
              const glm::vec4& color = glm::vec4(1.0f),
              const glm::vec4& uvRect = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f));

private:
    void flush();

    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint ebo_ = 0;

    GLuint currentShader_ = 0;
    GLuint currentTexture_ = 0;

    std::vector<SpriteVertex> vertices_;
    std::vector<GLuint> indices_;

    static constexpr size_t MAX_SPRITES = 1000;
    static constexpr size_t MAX_VERTICES = MAX_SPRITES * 4;
    static constexpr size_t MAX_INDICES = MAX_SPRITES * 6;
};
