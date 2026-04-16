CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iinclude
LDFLAGS := -lglfw -lGLEW -lGL -lopenal

SRC := \
	src/main.cpp \
	src/Game.cpp \
	src/Player.cpp \
	src/Camera.cpp \
	src/Combat.cpp \
	src/ParticleSystem.cpp \
	src/Enemy.cpp \
	src/Collision.cpp \
	src/ShaderProgram.cpp \
	src/AudioManager.cpp \
	src/ResourceManager.cpp \
	src/SpriteBatcher.cpp \
	src/SkeletonSystem.cpp \
	src/AnimationSystem.cpp
OBJ := $(SRC:.cpp=.o)
TARGET := battle_arena

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
