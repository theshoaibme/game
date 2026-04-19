# ShadowStrike: Legacy Battle (C++ + OpenGL/GLUT)

A high-fidelity 2D fighting game engine built with a custom Entity Component System (ECS) and modern rendering techniques.

---

## 🚀 Overview / সংক্ষিপ্ত বিবরণ

**ShadowStrike** is a 2D battle arena game where you engage in tactical combat against an AI-driven enemy. Built from the ground up using C++ and OpenGL, it demonstrates advanced game engine concepts like ECS, Sprite Batching, and FSM-based AI.

**ShadowStrike** হলো একটি ২ডি ব্যাটল এরিনা গেম যেখানে আপনি এআই (AI) চালিত শত্রুর বিরুদ্ধে যুদ্ধ করেন। এটি সি++ (C++) এবং ওপেনজিএল (OpenGL) ব্যবহার করে তৈরি করা হয়েছে এবং এতে ECS, স্প্রাইট ব্যাচিং এবং এআই-এর মতো উন্নত গেম ইঞ্জিন কনসেপ্ট ব্যবহার করা হয়েছে।

---

## 📝 Detailed Game Plan (Bangla) / বিস্তারিত গেম প্ল্যান

এই সেকশনে ShadowStrike গেমটির বর্তমান অবস্থা এবং ভবিষ্যতের পরিকল্পনা বিস্তারিতভাবে দেওয়া হলো।

### ১. গেমের উদ্দেশ্য (Game Objective)
ShadowStrike একটি ফাস্ট-পেসড ২ডি ফাইটিং গেম যেখানে প্লেয়ার একজন হিরো হিসেবে এআই চালিত শত্রুর সাথে যুদ্ধ করবে। গেমটির মূল লক্ষ্য হলো শত্রুর হেলথ কমিয়ে তাকে পরাজিত করা এবং বিভিন্ন রাউন্ডে জয়লাভ করে টুর্নামেন্ট জেতা।

### ২. বর্তমান ফিচারসমূহ (Current Features)
- **অ্যানিমেশন সিস্টেম**: হিরো এবং এনিমি উভয়ের জন্য হাঁটা, দৌড়ানো, লাফানো এবং অ্যাটাক অ্যানিমেশন।
- **কম্ব্যাট সিস্টেম**: ৪টি ভিন্ন ধরনের আক্রমণ (Kick, Punch, Knife, Gun) এবং প্রতিটি আক্রমণের জন্য আলাদা হিটবক্স।
- **স্মার্ট এআই (Smart AI)**: এনিমি প্লেয়ারকে তাড়া করে এবং নির্দিষ্ট দূরত্বে আসলে আক্রমণ করে।
- **ভিজ্যুয়াল এফেক্টস (VFX)**: আঘাতের সময় রক্ত (Blood) এবং স্পার্ক (Spark) পার্টিকেল এফেক্টস এবং ড্যামেজ দেখানোর জন্য ফ্লোটিং টেক্সট।
- **মাল্টি-রাউন্ড সিস্টেম**: টুর্নামেন্ট মোড যেখানে প্রতি রাউন্ড শেষে স্ট্যাটাস রিসেট হয় এবং পরবর্তী রাউন্ডে যাওয়া যায়।
- **সাউন্ড ও মিউজিক**: অ্যাকশন প্যাকড ব্যাকগ্রাউন্ড মিউজিক এবং যুদ্ধের সাউন্ড এফেক্টস।

### ৩. টেকনিক্যাল বৈশিষ্ট্য (Technical Features)
- **ECS আর্কিটেকচার**: মডুলার কোড স্ট্রাকচার যা গেমের পারফরম্যান্স বৃদ্ধি করে।
- **কাস্টম রেন্ডারিং**: আধুনিক শেডার (GLSL) এবং স্প্রাইট ব্যাচিং ব্যবহার করে স্মুথ ভিজ্যুয়াল।
- **হাই-রেজোলিউশন অ্যাসেটস**: সমস্ত ক্যারেক্টার ফ্রেম ৬৪০x৬৪০ রেজোলিউশনে অপ্টিমাইজ করা।
- **রেসপনসিভ ইউআই (UI)**: ফুল-স্ক্রিন মোডেও ইউআই এলিমেন্টগুলো সঠিকভাবে স্কেল হয়।

### ৪. ভবিষ্যত পরিকল্পনা / রোডম্যাপ (Roadmap)
- [ ] **নতুন লেভেল ও এনভায়রনমেন্ট**: বিভিন্ন ব্যাকগ্রাউন্ড এবং প্যারালাক্স স্ক্রলিং ইফেক্ট যোগ করা।
- [ ] **স্পেশাল অ্যাবিলিটি**: হিরোর জন্য "আলটিমেট পাওয়ার" বা স্পেশাল কম্বো মুভ যোগ করা।
- [ ] **আইটেম ও পাওয়ার-আপস**: গেমের মাঝে হেলথ প্যাক বা স্পিড বুস্ট আইটেম ড্রপ করা।
- [ ] **লোকাল মাল্টিপ্লেয়ার**: একই কিবোর্ড ব্যবহার করে দুইজন প্লেয়ারের লড়াই করার সুবিধা।
- [ ] **বস ফাইট (Boss Fight)**: প্রতি ৫ রাউন্ড অন্তর একজন শক্তিশালী "বস" শত্রুর মোকাবিলা করা।

---

## ✨ Key Features (English)

- **Custom ECS Architecture**: Modular and high-performance entity management.
- **Combat System**: 4 distinct attack types (Kick, Punch, Knife, Gun) with unique hitboxes.
- **Advanced AI**: State-machine driven enemy behavior (Idle, Chase, Attack).
- **Modern Rendering**: Parallax scrolling, sprite batching, and GLSL shaders.
- **Bilingual Support**: Foundation for English and Bangla localization.
- **Tournament Mode**: Multi-round battle system with round-over UI.

---

## 🛠️ Tech Stack

- **Language**: C++17
- **Graphics**: OpenGL (Modern Shaders + Fixed Function)
- **Windowing**: GLUT (FreeGLUT)
- **Audio**: OpenAL
- **Mathematics**: Custom `CustomMath.h` (Vectors, Matrices)

---

## 🎮 Controls / কন্ট্রোলসমূহ

| Action | Key |
| :--- | :--- |
| **Move** | `W`, `A`, `S`, `D` / Arrow Keys |
| **Run** | `Left Shift` |
| **Attack** | `F` or `J` |
| **Select Attack** | `1` (Kick), `2` (Punch), `3` (Knife), `4` (Gun) |
| **Exit** | `Esc` |

---

## 🏗️ Building the Project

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

---

## 📜 Project Structure

- `/src`: Implementation files (`.cpp`)
- `/include`: Header files (`.h`)
- `/assets`: Textures and sprites
- `/music`: Sound effects and background tracks
- `/shaders`: GLSL vertex and fragment shaders




# //To run the human jusst:
g++ human.cpp -o human -lGL -lGLU -lglut -lm && ./human
