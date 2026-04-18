# ShadowStrike: Legacy Battle (C++ + OpenGL/GLUT)

A high-fidelity 2D fighting game engine built with a custom Entity Component System (ECS) and modern rendering techniques.

## 🚀 Overview / সংক্ষিপ্ত বিবরণ

**ShadowStrike** is a 2D battle arena game where you engage in tactical combat against an AI-driven enemy. Built from the ground up using C++ and OpenGL, it demonstrates advanced game engine concepts like ECS, Sprite Batching, and FSM-based AI.

**ShadowStrike** হলো একটি ২ডি ব্যাটল এরিনা গেম যেখানে আপনি এআই (AI) চালিত শত্রুর বিরুদ্ধে যুদ্ধ করেন। এটি সি++ (C++) এবং ওপেনজিএল (OpenGL) ব্যবহার করে তৈরি করা হয়েছে এবং এতে ECS, স্প্রাইট ব্যাচিং এবং এআই-এর মতো উন্নত গেম ইঞ্জিন কনসেপ্ট ব্যবহার করা হয়েছে।

## ✨ Key Features / মূল বৈশিষ্ট্যসমূহ

- **Custom ECS Architecture**: Modular and high-performance entity management.
- **Combat System**: 4 distinct attack types (Kick, Punch, Knife, Gun) with unique hitboxes.
- **Advanced AI**: State-machine driven enemy behavior (Idle, Chase, Attack).
- **Modern Rendering**: Parallax scrolling, sprite batching, and GLSL shaders.
- **Bilingual Support**: Foundation for English and Bangla localization.
- **Tournament Mode**: Multi-round battle system with round-over UI.

## 🛠️ Tech Stack / প্রযুক্তিসমূহ

- **Language**: C++17
- **Graphics**: OpenGL (Legacy Fixed Function + Modern Shaders)
- **Windowing**: GLUT (FreeGLUT)
- **Audio**: OpenAL
- **Mathematics**: Custom `CustomMath.h` (Vectors, Matrices)

## 📖 Documentation / ডকুমেন্টেশন

For a deep dive into the code logic and architecture, please see:
[Full Architecture Walkthrough (English & Bangla)](file:///Users/ratulhasan/.gemini/antigravity/brain/bb7066f3-8065-4f97-a1e4-2fb2614f5212/walkthrough.md)

## 🎮 Controls / কন্ট্রোলসমূহ

| Action | Key |
| :--- | :--- |
| **Move** | `W`, `A`, `S`, `D` |
| **Run** | `Left Shift` |
| **Attack** | `F` or `J` |
| **Select Attack** | `1` (Kick), `2` (Punch), `3` (Knife), `4` (Gun) |
| **Exit** | `Esc` |

## 🏗️ Building the Project / প্রজেক্টটি বিল্ড করা

### Dependencies
- **MacOS**: GLUT is built-in. Use Homebrew for OpenAL if needed.
- **Linux**: `sudo apt install freeglut3-dev libopenal-dev`

### Build Command
```bash
# Using CMake
cmake -S . -B build
cmake --build build

# Using Makefile
make -j
```

## 📜 Project Structure / প্রজেক্ট স্ট্রাকচার

- `/src`: Implementation files (`.cpp`)
- `/include`: Header files (`.h`)
- `/assets`: Textures and sprites
- `/music`: Sound effects and background tracks
- `/shaders`: GLSL vertex and fragment shaders
