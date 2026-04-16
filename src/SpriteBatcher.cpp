#include "SpriteBatcher.h"
#include <glm/gtc/matrix_transform.hpp>

SpriteBatcher::SpriteBatcher() {
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, MAX_VERTICES * sizeof(SpriteVertex), nullptr, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, MAX_INDICES * sizeof(GLuint), nullptr, GL_DYNAMIC_DRAW);

    // Position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex), (void*)offsetof(SpriteVertex, position));
    // UV
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex), (void*)offsetof(SpriteVertex, uv));
    // Color
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex), (void*)offsetof(SpriteVertex, color));

    glBindVertexArray(0);

    vertices_.reserve(MAX_VERTICES);
    indices_.reserve(MAX_INDICES);
}

SpriteBatcher::~SpriteBatcher() {
    glDeleteVertexArrays(1, &vao_);
    glDeleteBuffers(1, &vbo_);
    glDeleteBuffers(1, &ebo_);
}

void SpriteBatcher::begin(GLuint shaderProgram, const glm::mat4& projection, const glm::mat4& view) {
    currentShader_ = shaderProgram;
    glUseProgram(currentShader_);
    
    // Set uniforms (assuming the shader has these)
    GLint projLoc = glGetUniformLocation(currentShader_, "projection");
    GLint viewLoc = glGetUniformLocation(currentShader_, "view");
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]);
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);

    vertices_.clear();
    indices_.clear();
    currentTexture_ = 0;
}

void SpriteBatcher::end() {
    flush();
}

void SpriteBatcher::draw(GLuint textureID, 
                         const glm::vec2& position, 
                         const glm::vec2& size, 
                         float rotation, 
                         const glm::vec4& color,
                         const glm::vec4& uvRect) {
    if (currentTexture_ != 0 && currentTexture_ != textureID) {
        flush();
    }
    currentTexture_ = textureID;

    if (vertices_.size() + 4 > MAX_VERTICES) {
        flush();
    }

    uint32_t offset = static_cast<uint32_t>(vertices_.size());

    // Sprite Quad: 0--1
    //              |  |
    //              3--2
    
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position, 0.0f));
    model = glm::rotate(model, rotation, glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, glm::vec3(size, 1.0f));

    glm::vec4 pos0 = model * glm::vec4(-0.5f,  0.5f, 0.0f, 1.0f);
    glm::vec4 pos1 = model * glm::vec4( 0.5f,  0.5f, 0.0f, 1.0f);
    glm::vec4 pos2 = model * glm::vec4( 0.5f, -0.5f, 0.0f, 1.0f);
    glm::vec4 pos3 = model * glm::vec4(-0.5f, -0.5f, 0.0f, 1.0f);

    vertices_.push_back({glm::vec2(pos0), glm::vec2(uvRect.x, uvRect.y + uvRect.w), color});
    vertices_.push_back({glm::vec2(pos1), glm::vec2(uvRect.x + uvRect.z, uvRect.y + uvRect.w), color});
    vertices_.push_back({glm::vec2(pos2), glm::vec2(uvRect.x + uvRect.z, uvRect.y), color});
    vertices_.push_back({glm::vec2(pos3), glm::vec2(uvRect.x, uvRect.y), color});

    indices_.push_back(offset + 0);
    indices_.push_back(offset + 1);
    indices_.push_back(offset + 2);
    indices_.push_back(offset + 2);
    indices_.push_back(offset + 3);
    indices_.push_back(offset + 0);
}

void SpriteBatcher::flush() {
    if (vertices_.empty()) return;

    glBindTexture(GL_TEXTURE_2D, currentTexture_);
    
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferSubData(GL_ARRAY_BUFFER, 0, vertices_.size() * sizeof(SpriteVertex), vertices_.data());

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, indices_.size() * sizeof(GLuint), indices_.data());

    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices_.size()), GL_UNSIGNED_INT, 0);

    vertices_.clear();
    indices_.clear();
}
