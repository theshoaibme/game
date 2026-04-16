#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "Game.h"

namespace {
Game gGame;
bool gFirstMouse = true;
double gLastX = 640.0;
double gLastY = 360.0;

void framebufferSizeCallback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}

void keyCallback(GLFWwindow* window, int key, int, int action, int) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    gGame.handleInput(key, action);
}

void cursorCallback(GLFWwindow*, double xpos, double ypos) {
    if (gFirstMouse) {
        gLastX = xpos;
        gLastY = ypos;
        gFirstMouse = false;
    }

    const float xOffset = static_cast<float>(xpos - gLastX);
    const float yOffset = static_cast<float>(gLastY - ypos);
    gLastX = xpos;
    gLastY = ypos;
    gGame.handleMouse(xOffset, yOffset);
}
}  // namespace

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Battle Hero", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetKeyCallback(window, keyCallback);
    glfwSetCursorPosCallback(window, cursorCallback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, 1280, 720);
    glEnable(GL_DEPTH_TEST);

    if (!gGame.init()) {
        std::cerr << "Game initialization failed" << std::endl;
        gGame.shutdown();
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    const double timeStep = 1.0 / 60.0;
    double lastTime = glfwGetTime();
    double accumulator = 0.0;

    while (!glfwWindowShouldClose(window)) {
        double currentTime = glfwGetTime();
        double frameTime = currentTime - lastTime;
        if (frameTime > 0.25) frameTime = 0.25; // Cap to avoid spiral of death
        lastTime = currentTime;
        accumulator += frameTime;

        glfwPollEvents();

        while (accumulator >= timeStep) {
            gGame.update(static_cast<float>(timeStep));
            accumulator -= timeStep;
        }

        gGame.render();
        glfwSwapBuffers(window);
    }

    gGame.shutdown();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
