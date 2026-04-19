/**
 * @file SpriteBatcher.cpp
 * @brief Implementation of the optimized quad-based sprite rendering system.
 */

#include "SpriteBatcher.h"
#include <iostream>

/** @brief Initializes the batcher's VAO and VBO with a default quad. */
bool SpriteBatcher::init() {
    // 1. Create a quad (2 triangles)
    // Coords: (-0.5, -0.5) to (0.5, 0.5)
    // UVs: (0, 0) to (1, 1)
    float vertices[] = {
        // Pos      // UV
        -0.5f, -0.5f,  0.0f, 0.0f,
         0.5f, -0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  1.0f, 1.0f,
        
        -0.5f, -0.5f,  0.0f, 0.0f,
         0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.0f, 1.0f
    };

#ifdef __APPLE__
    glGenVertexArraysAPPLE(1, &vao_);
#else
    glGenVertexArrays(1, &vao_);
#endif
    glGenBuffers(1, &vbo_);

#ifdef __APPLE__
    glBindVertexArrayAPPLE(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Position attribute
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    // TexCoords attribute
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glBindVertexArrayAPPLE(0);
#else
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Position attribute
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    // TexCoords attribute
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glBindVertexArray(0);
#endif
    return true;
}

/** @brief Begins a new rendering batch. */
void SpriteBatcher::begin(const math::Mat4& projectionView) {
    viewProjMatrix_ = projectionView;
}

/** @brief [Placeholder] Ends the current rendering batch. */
void SpriteBatcher::end() {
    // No-op
}

/** @brief Sets the rendering mode (Texture, Solid Color, etc.). */
void SpriteBatcher::setMode(int mode) {
    uMode_ = mode;
}

/**
 * @brief Submits a sprite for rendering.
 * 
 * @param texture OpenGL texture ID.
 * @param position World space position.
 * @param size Scale of the sprite.
 * @param rotation Rotation in degrees.
 * @param color RGBA color tint.
 * @param uvRect Normalized UV coordinates [x, y, w, h].
 * @param flipX Whether to flip horizontally.
 */
void SpriteBatcher::draw(GLuint texture, 
                         const math::Vec3& position, 
                         const math::Vec2& size, 
                         float rotation, 
                         const float color[4], 
                         const float uvRect[4],
                         bool flipX) {
    
    // Ensure texture unit 0 is active
    glActiveTexture(GL_TEXTURE0);
    
    if (uMode_ == 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texture);
    } else {
        glDisable(GL_TEXTURE_2D);
    }

    // Compute Model Matrix: T * R * S
    math::Mat4 model = math::Mat4::translate(position);
    if (rotation != 0.0f) {
        model = model * math::Mat4::rotate(rotation, math::Vec3(0, 0, 1));
    }
    model = model * math::Mat4::scale(math::Vec3(size.x, size.y, 1.0f));

    math::Mat4 mvp = viewProjMatrix_ * model;

    // Handle horizontal flipping via UV manipulation
    float finalUV[4] = { uvRect[0], uvRect[1], uvRect[2], uvRect[3] };
    if (flipX) {
        finalUV[0] = uvRect[0] + uvRect[2];
        finalUV[2] = -uvRect[2];
    }

    // We rely on the active ShaderProgram to have a uniform named "uMVP", "uUVRect", "uColor", and "uMode"
    GLint program;
    glGetIntegerv(GL_CURRENT_PROGRAM, &program);
    if (program > 0) {
        glUniformMatrix4fv(glGetUniformLocation(program, "uMVP"), 1, GL_FALSE, mvp.m);
        glUniform4f(glGetUniformLocation(program, "uColor"), color[0], color[1], color[2], color[3]);
        glUniform4f(glGetUniformLocation(program, "uUVRect"), finalUV[0], finalUV[1], finalUV[2], finalUV[3]);
        glUniform1i(glGetUniformLocation(program, "uMode"), uMode_);
        glUniform1f(glGetUniformLocation(program, "uTime"), uTime_);
        // Bind the sprite sampler to texture unit 0
        glUniform1i(glGetUniformLocation(program, "sprite"), 0);
    }

#ifdef __APPLE__
    glBindVertexArrayAPPLE(vao_);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArrayAPPLE(0);
#else
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
#endif

    if (uMode_ == 0) glDisable(GL_TEXTURE_2D);
}
