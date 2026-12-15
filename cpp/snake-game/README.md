# Qt Snake Game in C++ 🐍

I built this game as my first few programs in C++ using **Qt 6** and **CMake**. Tested and built on Fedora Linux, and ready to compile on **Windows**, **macOS** as well.

---

## 🎮 Controls

- **Arrow Keys** (`↑` `↓` `←` `→`): Move the snake
- **`R` Key**: Restart after Game Over

---

## 🛠️ Step 1: Install Required Tools

Before building the game, make sure you have a **C++ compiler**, **CMake**, and **Qt 6** installed for your operating system.

### 🐧 Linux

- **Fedora:**
  ```bash
  sudo dnf install gcc-c++ cmake qt6-qtbase-devel
  ```
- **Ubuntu / Debian:**
  ```bash
  sudo apt update
  sudo apt install build-essential cmake qt6-base-dev
  ```
- **Arch Linux:**
  ```bash
  sudo pacman -S base-devel cmake qt6-base
  ```

### 🍎 macOS (via Homebrew)

```bash
brew install cmake qt@6
```

### 🪟 Windows

1. Download and install **CMake** from [cmake.org](https://cmake.org) _(select "Add CMake to the system PATH" during setup)_.
2. Download the **Qt Online Installer** from [qt.io](https://qt.io) and install **Qt 6** along with **MinGW** (or MSVC).

---

## 🚀 Step 2: Download & Run the Game

1. **Clone this repository:**

   ```bash
   git clone https://github.com
   cd first-repo/cpp/snake-game
   ```

   _(Note: If `snake-game` is directly in the root of `first-repo` rather than inside `cpp/`, run `cd first-repo/snake-game` instead.)_

2. **Build the project using CMake:**

   ```bash
   cmake -B build
   cmake --build build
   ```

   _(macOS users: If CMake cannot find Qt automatically, run `cmake -B build -DCMAKE_PREFIX_PATH=$(brew --prefix qt@6)` instead of the first line.)_

3. **Launch the game:**
   - **Linux / macOS:**
     ```bash
     ./build/QtSnakeGame
     ```
   - **Windows:**
     ```powershell
     .\build\QtSnakeGame.exe
     ```

---

## 🎬 Gameplay Preview

Watch the game in action (0:02–0:13):

[![Gameplay](gameplay.mp4)](gameplay.mp4)

---

## 📁 Project Files

```text
snake-game/
├── main.cpp          # Starts the Qt application window
├── snakegame.h       # SnakeGame class and variable declarations
├── snakegame.cpp     # Game loop, collision logic, and graphics rendering
├── CMakeLists.txt    # Cross-platform CMake build configuration
└── README.md         # Setup and run guide
```
