#include "SpriteBatcher.h"
#include <iostream>

bool SpriteBatcher::init() {
    return true; // No complex initialization needed for Fixed-Function
}

void SpriteBatcher::begin(const math::Mat4& projectionView) {
    pvMatrix_ = projectionView;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // In Fixed Function, we load the combined matrix into the ModelView
    // and keep Projection as identity for simplicity in this 2.5D context
}

void SpriteBatcher::end() {
    // No-op for immediate mode
}

void SpriteBatcher::draw(GLuint texture, 
                         const math::Vec3& position, 
                         const math::Vec2& size, 
                         float rotation, 
                         const float color[4], 
                         const float uvRect[4]) {
    
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    
    // Apply transformations
    glTranslatef(position.x, position.y, position.z);
    glRotatef(rotation, 0, 0, 1);
    glScalef(size.x, size.y, 1.0f);
    
    glColor4f(color[0], color[1], color[2], color[3]);
    
    glBegin(GL_QUADS);
    // (0, 1) --- (1, 1)
    //   |          |
    // (0, 0) --- (1, 0)
    
    // Bottom-Left
    glTexCoord2f(uvRect[0], uvRect[1]);
    glVertex3f(-0.5f, -0.5f, 0.0f);
    
    // Bottom-Right
    glTexCoord2f(uvRect[0] + uvRect[2], uvRect[1]);
    glVertex3f(0.5f, -0.5f, 0.0f);
    
    // Top-Right
    glTexCoord2f(uvRect[0] + uvRect[2], uvRect[1] + uvRect[3]);
    glVertex3f(0.5f, 0.5f, 0.0f);
    
    // Top-Left
    glTexCoord2f(uvRect[0], uvRect[1] + uvRect[3]);
    glVertex3f(-0.5f, 0.5f, 0.0f);
    
    glEnd();
    
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}
