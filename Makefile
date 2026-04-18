CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude
ifeq ($(shell uname), Darwin)
    LDFLAGS = -framework GLUT -framework OpenGL -framework OpenAL
else
    LDFLAGS = -lglut -lGL -lGLU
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
      $(SRC_DIR)/AudioManager.cpp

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
