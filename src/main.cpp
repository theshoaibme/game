#include <GL/glut.h>
#include <iostream>
#include <chrono>

#include "../include/Game.h"

// Global Game instance
Game gGame;

// Timing
auto lastTime = std::chrono::high_resolution_clock::now();

void display() {
    auto currentTime = std::chrono::high_resolution_clock::now();
    float dt = std::chrono::duration<float>(currentTime - lastTime).count();
    lastTime = currentTime;

    gGame.update(dt);
    
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    gGame.render();
    
    glutSwapBuffers();
}

void idle() {
    glutPostRedisplay();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    // Camera aspect ratio update logic will go here
}

void keyboard(unsigned char key, int /*x*/, int /*y*/) {
    if (key == 27) { // ESC
        exit(0);
    }
    gGame.handleInput(key, 1); // 1 for Press
}

void keyboardUp(unsigned char key, int /*x*/, int /*y*/) {
    gGame.handleInput(key, 0); // 0 for Release
}

int main(int argc, char** argv) {
    // 1. Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("ShadowStrike - Legacy GLUT Engine");

    // 2. Initialize Game
    if (!gGame.init()) {
        std::cerr << "Failed to initialize Game" << std::endl;
        return -1;
    }

    // 3. Set Callbacks
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);

    // 4. OpenGL Defaults for Fixed Function
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    std::cout << "ShadowStrike Started (Legacy GLUT Mode)" << std::endl;

    // 5. Start Loop
    glutMainLoop();

    return 0;
}
