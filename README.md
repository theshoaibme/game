# Strategic Battle Arena 2D (C++ + OpenGL GLUT)

A colorful cartoon-style 2D strategic battle arena game for lab projects.

## Features

- OOP-based modular architecture
- Player movement with WASD
- 4 maps:
	- Forest Arena
	- Desert Arena
	- Ice Map
	- Industrial Zone
- 6 bomb types:
	- Normal Bomb
	- Cluster Bomb
	- Timer Bomb
	- Sticky Bomb
	- Smoke Bomb
	- Flash Bomb
- Health system, damage, collision, respawn
- Breakable obstacles and zone control
- HUD: health bar, score, bomb count, timer
- Game over screen

## Class Structure

- `Player` class: movement stats, health, score, inventory, stun and respawn
- `Bomb` class: all bomb behaviors and fuse/radius/damage config
- `Game` class: main gameplay logic, loop update, render orchestration
- `Map` class: map themes, walls, obstacles, zones, respawn points
- `Collision` class: collision helpers (circle-circle, circle-rect, point-rect)
- `UI` class: health bar, game info and game over drawing

## Controls

- Move: `W A S D`
- Place selected bomb: `Space`
- Select bomb:
	- `1` Normal
	- `2` Cluster
	- `3` Timer
	- `4` Sticky
	- `5` Smoke
	- `6` Flash
- Select character:
	- `7` Ranger
	- `8` Bomber
	- `9` Tank
	- `0` Rogue
- Select map:
	- `F` Forest
	- `D` Desert
	- `I` Ice
	- `O` Industrial
- Restart after game over: `R`
- Exit: `Esc`

## Build (Linux)

Install dependencies:

```bash
sudo apt update
sudo apt install -y build-essential cmake freeglut3-dev libglu1-mesa-dev mesa-common-dev
```

Configure and build:

```bash
cmake -S . -B build
cmake --build build -j
```

Run:

```bash
./build/battle_arena
```

Alternative build with Makefile:

```bash
make -j
./battle_arena
```

## Notes for Lab Project

- Code is intentionally beginner-friendly but modular and extensible.
- Multiplayer can be added later by extending `Game` with network/session management and separating local vs remote `Player` controllers.
