CXX = g++
CXXFLAGS = -std=c++17 -O2 -g -fsanitize=address -Wall -Wextra -Iinclude -I/usr/local/include -I/opt/homebrew/include -DGL_SILENCE_DEPRECATION
ifeq ($(shell uname), Darwin)
    LDFLAGS = -framework GLUT -framework OpenGL -framework OpenAL -L/usr/local/lib -L/opt/homebrew/lib -fsanitize=address
else
    LDFLAGS = -lglut -lGL -lGLU -lopenal -fsanitize=address
endif

SRC_DIR = src
OBJ_DIR = src
INC_DIR = include

# Core Engine Files
SRC = $(SRC_DIR)/main.cpp \
      $(SRC_DIR)/Game.cpp \
      $(SRC_DIR)/Camera.cpp \
      $(SRC_DIR)/ResourceManager.cpp \
      $(SRC_DIR)/SpriteBatcher.cpp \
      $(SRC_DIR)/SkeletonSystem.cpp \
      $(SRC_DIR)/AnimationSystem.cpp \
      $(SRC_DIR)/ParallaxSystem.cpp \
      $(SRC_DIR)/StageRenderer.cpp \
      $(SRC_DIR)/BackgroundRenderer.cpp \
      $(SRC_DIR)/OrientationSystem.cpp \
      $(SRC_DIR)/AISystem.cpp \
      $(SRC_DIR)/HUD.cpp \
      $(SRC_DIR)/ShaderProgram.cpp \
      $(SRC_DIR)/AudioManager.cpp \
      $(SRC_DIR)/Collision.cpp \
      $(SRC_DIR)/ParticleSystem.cpp \
      $(SRC_DIR)/Player.cpp \
      $(SRC_DIR)/Enemy.cpp \
      $(SRC_DIR)/Combat.cpp

OBJ = $(SRC:.cpp=.o)
TARGET = battle_arena

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
