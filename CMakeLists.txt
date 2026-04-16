cmake_minimum_required(VERSION 3.16)
project(BattleHero3D LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm REQUIRED)
find_package(OpenAL REQUIRED)

add_executable(battle_arena
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Camera.cpp
    src/Combat.cpp
    src/ParticleSystem.cpp
    src/Enemy.cpp
    src/Collision.cpp
    src/ShaderProgram.cpp
    src/AudioManager.cpp
    src/ResourceManager.cpp
    src/SpriteBatcher.cpp
    src/SkeletonSystem.cpp
    src/AnimationSystem.cpp
    src/BackgroundRenderer.cpp
)

target_include_directories(battle_arena PRIVATE include)

target_link_libraries(battle_arena PRIVATE
    OpenGL::GL
    glfw
    GLEW::GLEW
    glm::glm
    OpenAL::OpenAL
)
