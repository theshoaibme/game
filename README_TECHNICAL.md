# ShadowStrike: Technical Engine Reference

Welcome to the internal documentation for the ShadowStrike Engine. This README is intended for developers who want to understand the engine's core systems and how to extend them.

---

## 🏗️ Engine Core: ECS (Entity Component System)

The engine is built on a custom ECS architecture defined in `include/ECS.h`. This design promotes high performance and modularity.

### Adding a New Component
1. Define your struct in `include/Components.h`.
2. Ensure it contains only data (POD).
3. Register it with the `ECSCoordinator` in `Game::init()`.

### Creating a New System
Systems are logic-only classes that iterate over entities with specific components. 
Example: `AnimationSystem` only processes entities that have both `SpriteComponent` and `TransformComponent`.

---

## 🎨 Rendering Pipeline

The rendering system is designed for 2D batching:
- **`SpriteBatcher`**: Collects all drawing commands and executes them in a single GL draw call.
- **`ShaderProgram`**: Manages GLSL shader compilation and uniform passing.
- **`ResourceManager`**: Singleton that handles texture caching and deduplication.

### Shaders
Located in `/shaders`:
- `sprite_vertex.glsl`: Handles MVP transformations and UV passing.
- `sprite_fragment.glsl`: Performs texture sampling and color modulation.

---

## ⚔️ Combat & Physics

### Hit Detection
The engine uses a 1D AABB collision check on the X-axis for combat, as seen in `Game::update()`:
```cpp
float dist = std::abs(playerX - enemyX);
if (dist < range) { /* Hit! */ }
```

### Gravity & Movement
A simple Euler integration physics loop handles gravity and floor clamping:
```cpp
velocity.y -= gravity * dt;
position.y += velocity.y * dt;
if (position.y < ground) { position.y = ground; velocity.y = 0; }
```

---

## 🤖 AI Logic (Enemy)

The enemy AI uses a state-machine architecture found in `AISystem.cpp`.
States include:
- `Idle`: Passive state.
- `Chase`: Moves toward the player's X position.
- `Attack`: Triggers a combat animation and hitbox check.
- `Cooldown`: Delay between consecutive attacks.

---

## 🔊 Audio & Localization

- **Audio**: Managed by `AudioManager` using OpenAL. Supports WAV format.
- **Localization**: Managed by `LocalizationManager`. Strings are indexed by keys and can be swapped at runtime.

---

## 📘 Deep Dive
For a line-by-line explanation of the code, refer to the:
[Technical Guide (English & Bangla)](file:///Users/ratulhasan/.gemini/antigravity/brain/bb7066f3-8065-4f97-a1e4-2fb2614f5212/technical_guide.md)
