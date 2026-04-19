/**
 * @file main.cpp
 * @brief Entry point and GLUT event handling implementation.
 */

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES 1
#endif
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#include <GL/glext.h>
#endif
#include <chrono>
#include <iostream>

#include "../include/Game.h"

/** @brief Global Game instance. */
Game gGame;

/** @brief Global timing state. */
auto lastTime = std::chrono::high_resolution_clock::now();

/** @brief Primary GLUT display callback. Handles frame updates and rendering. */
void display() {
  try {
    GLenum err;
    while((err = glGetError()) != GL_NO_ERROR) {
      std::cerr << "[OpenGL Error before display] " << err << std::endl;
    }
    
    auto currentTime = std::chrono::high_resolution_clock::now();
    float dt = std::chrono::duration<float>(currentTime - lastTime).count();
    lastTime = currentTime;

    std::cout << "[DISPLAY] Updating..." << std::endl;
    gGame.update(dt);

    std::cout << "[DISPLAY] Clearing buffers..." << std::endl;
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    while((err = glGetError()) != GL_NO_ERROR) {
      std::cerr << "[OpenGL Error after clear] " << err << std::endl;
    }
    
    std::cout << "[DISPLAY] Rendering..." << std::endl;
    gGame.render();

    while((err = glGetError()) != GL_NO_ERROR) {
      std::cerr << "[OpenGL Error after render] " << err << std::endl;
    }
    
    std::cout << "[DISPLAY] Swapping buffers..." << std::endl;
    glutSwapBuffers();
  } catch (const std::exception& e) {
    std::cerr << "[ERROR] Display callback failed: " << e.what() << std::endl;
    exit(-1);
  }
}

/** @brief GLUT idle callback. Requests a screen redraw. */
void idle() { glutPostRedisplay(); }

/** @brief GLUT reshape callback. Handles window resizing and letterboxing logic. */
void reshape(int w, int h) {
  float targetAspect = 16.0f / 9.0f;
  float currentAspect = (float)w / (float)h;

  int viewW, viewH, viewX, viewY;

  if (currentAspect > targetAspect) {
    // Window is wider than 16:9 - Pillarboxing
    viewH = h;
    viewW = (int)(h * targetAspect);
    viewX = (w - viewW) / 2;
    viewY = 0;
  } else {
    // Window is taller than 16:9 - Letterboxing
    viewW = w;
    viewH = (int)(w / targetAspect);
    viewX = 0;
    viewY = (h - viewH) / 2;
  }

  glViewport(viewX, viewY, viewW, viewH);
}

/** @brief GLUT keyboard callback for key presses. */
void keyboard(unsigned char key, int /*x*/, int /*y*/) {
  if (key == 27) { // ESC
    exit(0);
  }
  gGame.handleInput(key, 1); // 1 for Press
}

/** @brief GLUT keyboard callback for key releases. */
void keyboardUp(unsigned char key, int /*x*/, int /*y*/) {
  gGame.handleInput(key, 0); // 0 for Release
}

/** @brief GLUT special key callback (arrows, etc.) for presses. */
void special(int key, int /*x*/, int /*y*/) {
  gGame.handleSpecialInput(key, 1);
}

/** @brief GLUT special key callback (arrows, etc.) for releases. */
void specialUp(int key, int /*x*/, int /*y*/) {
  gGame.handleSpecialInput(key, 0);
}

/** @brief GLUT mouse callback for click events. */
void mouse(int button, int state, int x, int y) {
  gGame.handleMouse(button, state, x, y);
}

/** @brief Main entry point. Initializes GLUT, OpenGL, and starts the game loop. */
int main(int argc, char **argv) {
  // Check for display on Linux
#ifndef __APPLE__
  if (!getenv("DISPLAY") && !getenv("WAYLAND_DISPLAY")) {
    std::cerr << "Error: No display found. Please run with X11 or Wayland server." << std::endl;
    return -1;
  }
#endif

  // 1. Initialize GLUT
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(1280, 720);
  
  // 2. Create window
  int window = glutCreateWindow("ShadowStrike");
  if (window == 0) {
    std::cerr << "Failed to create GLUT window" << std::endl;
    return -1;
  }
  
  std::cout << "Window created successfully" << std::endl;

  // 3. Initialize Game
  if (!gGame.init()) {
    std::cerr << "Failed to initialize Game" << std::endl;
    return -1;
  }

  // 4. Set Callbacks
  glutDisplayFunc(display);
  glutIdleFunc(idle);
  glutReshapeFunc(reshape);
  glutKeyboardFunc(keyboard);
  glutKeyboardUpFunc(keyboardUp);
  glutSpecialFunc(special);
  glutSpecialUpFunc(specialUp);
  glutMouseFunc(mouse);

  // 4. OpenGL Defaults for Fixed Function
  glEnable(GL_DEPTH_TEST);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

  std::cout << "ShadowStrike" << std::endl;

  // 5. Start Loop
  glutMainLoop();

  return 0;
}
