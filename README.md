# CPPND: Capstone Pac-Man Game

This project is a C++17 implementation of a Pac-Man style game built with SDL2 for the Udacity C++ Nanodegree Capstone.

It demonstrates OOP design, memory management, concurrency, file I/O, and pathfinding.

![Gameplay Demo](images/gameplay.gif)

## New Features Added and Expected Behavior

Compared to a basic single-entity arcade loop, this project adds the following features:

1. A* ghost pathfinding and ghost personalities.
- Blinky, Pinky, Inky, and Clyde compute different targets.
- Expected behavior: ghosts no longer move randomly; they chase/scatter with distinct patterns.

2. Global ghost mode switching (Scatter/Chase) and frightened/eaten states.
- Power pellets flip ghosts into vulnerable mode, and eaten ghosts return home before rejoining.
- Expected behavior: temporary player advantage after power pellet, then ghost recovery.

3. Multithreaded ghost updates via a custom thread pool.
- Ghost updates are queued concurrently and joined each frame.
- Expected behavior: smoother frame pacing when multiple ghosts update pathfinding.

4. Start screen and game-over flow with player name input.
- Player enters a name before gameplay; game-over screen supports restart/quit.
- Expected behavior: complete game session loop, not just a single run.

5. Persistent score files.
- `highscore.txt` stores best score, `game_history.txt` appends timestamped sessions.
- Expected behavior: high score survives restarts and top scores can be displayed.

6. Extra player inputs beyond movement.
- `P` toggles pause and `R` requests restart.
- Expected behavior: session can be paused/resumed and restarted without closing the app.

## Controls

- Arrow keys: move Pac-Man
- `P`: pause/resume
- `R`: restart current run
- `Enter`: start game from name screen, or play again on game-over screen
- `Esc`: quit from game-over screen
- `Backspace`: remove last character during name input

## Dependencies (Cross-Platform)

- C++ compiler with C++17 support
- CMake >= 3.7
- Make (or equivalent build tool)
- SDL2 development libraries

Reference links:
- CMake: https://cmake.org/download/
- SDL2: https://www.libsdl.org/
- MSYS2 (recommended Windows toolchain): https://www.msys2.org/

### Linux (Debian/Ubuntu)

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake make libsdl2-dev
```

### macOS (Homebrew)

```bash
brew update
brew install cmake sdl2
```

### Windows (MSYS2 MinGW64)

Install MSYS2, open the `MSYS2 MinGW x64` shell, then:

```bash
pacman -Syu
pacman -S --needed mingw-w64-x86_64-toolchain mingw-w64-x86_64-cmake mingw-w64-x86_64-make mingw-w64-x86_64-SDL2
```

## Build and Run

From project root:

```bash
mkdir -p build
cd build
cmake ..
make
./PacmanGame
```

## Udacity Workspace Build/Run

The project uses CMake + Make as required:

```bash
mkdir -p build
cd build
cmake ..
make
./PacmanGame
```

Build configuration is defined in:
- `CMakeLists.txt:1-3` (C++17 setup)
- `CMakeLists.txt:14` (SDL2 dependency)
- `CMakeLists.txt:17-19` (target and linking)

## Files Written by the Program

- `highscore.txt` (best score)
- `game_history.txt` (timestamp, player name, score)

Read/write implementation:
- `src/game.cpp:23-37`, `src/game.cpp:66-85`, `src/game.cpp:88-125`

## Project Structure

- `src/main.cpp`: startup, game session loop, start/game-over screens
- `src/game.cpp` / `src/game.h`: core game state, update loop, score I/O
- `src/entity.h`: base class for moving entities
- `src/pacman.cpp` / `src/pacman.h`: Pac-Man movement and wall collision
- `src/ghost.cpp` / `src/ghost.h`: ghost AI, states, path following
- `src/astar.cpp` / `src/astar.h`: A* pathfinding
- `src/controller.cpp` / `src/controller.h`: keyboard input handling
- `src/renderer.cpp` / `src/renderer.h`: SDL rendering and resource management
- `src/threadpool.h`: worker pool implementation

## Rubric Coverage (With File and Line References)

This section maps rubric criteria to concrete source locations.

### README (Required)

| Requirement | Status | Evidence |
|---|---|---|
| README includes build/run instructions | Met | `Build and Run` and `Udacity Workspace Build/Run` sections above |
| Additional libraries and cross-platform install instructions are provided | Met | `Dependencies (Cross-Platform)` section above |
| README lists added features and expected behavior/output | Met | `New Features Added and Expected Behavior` section above |
| README includes rubric mapping with code file + line references | Met | This `Rubric Coverage` section |

### Compiling and Testing (Required)

| Requirement | Status | Evidence |
|---|---|---|
| Compiles with CMake/Make in workspace | Met | `CMakeLists.txt:1-3`, `CMakeLists.txt:14`, `CMakeLists.txt:17-19` |
| Executable target exists and runs as `PacmanGame` | Met | `CMakeLists.txt:17`, run command in `Build and Run` section |

### Loops, Functions, I/O (Meet at least 2)

| Criterion | Status | Evidence |
|---|---|---|
| Variety of control structures and functions | Met | `src/game.cpp:137-188`, `src/game.cpp:190-294`, `src/ghost.cpp:30-205`, `src/controller.cpp:12-82` |
| Reads/writes external files as part of operation | Met | `src/game.cpp:23-37`, `src/game.cpp:66-85`, `src/game.cpp:88-125` |
| Accepts and processes user input beyond movement | Met | `src/controller.cpp:39-45`, `src/controller.cpp:51-67`, `src/controller.cpp:69-80` |
| Uses vectors/arrays and constant variables | Met | `src/game.h:37-70`, `src/main.cpp:8-14`, `src/ghost.cpp:12-20` |

### Object-Oriented Programming (Meet at least 3)

| Criterion | Status | Evidence |
|---|---|---|
| Classes with clear access specifiers | Met | `src/game.h:17-91`, `src/ghost.h:64-117`, `src/renderer.h:11-42`, `src/controller.h:7-16` |
| Constructors use member initialization lists | Met | `src/game.cpp:16-21`, `src/ghost.h:68-74`, `src/pacman.h:12-16`, `src/renderer.cpp:8-14` |
| Abstraction of implementation details from interface | Met | `src/renderer.h:23-33` with implementation in `src/renderer.cpp:45-358`; `src/ghost.h:76-117` with implementation in `src/ghost.cpp:30-425` |
| Inheritance hierarchy with shared base behavior | Met | `src/entity.h:4-26`, `src/pacman.h:8`, `src/ghost.h:64` |
| Template used to generalize behavior | Met | `src/threadpool.h:18-20`, `src/threadpool.h:52-69` |
| Overloaded function requirement | Not claimed | No overloaded method family is used for rubric credit |

### Memory Management (Meet at least 3)

| Criterion | Status | Evidence |
|---|---|---|
| Pass-by-reference usage in function declarations | Met | `src/controller.h:9-15`, `src/game.cpp:137`, `src/ghost.cpp:30`, `src/pacman.cpp:7` |
| Destructor used where resource cleanup is needed | Met | `src/renderer.h:15`, `src/renderer.cpp:39-43`, `src/threadpool.h:72-80` |
| RAII/scoped object lifetime usage | Met | `src/main.cpp:16-41`, `src/game.cpp:223-230`, `src/threadpool.h:31-50` |
| Smart pointers used instead of raw owning pointers | Met | `src/game.h:68`, `src/game.cpp:40-43` |
| Rule-of-5 style copy/move control where needed | Met | `src/renderer.h:17-21` |
| Move semantics used where appropriate | Met | `src/threadpool.h:43`, `src/threadpool.h:58` |

### Concurrency (Meet at least 2)

| Criterion | Status | Evidence |
|---|---|---|
| Multiple threads used during execution | Met | `src/threadpool.h:23`, `src/threadpool.h:31-50`, `src/game.cpp:226-244` |
| Future-based async task handoff | Met | `src/game.cpp:226-244`, `src/threadpool.h:20`, `src/threadpool.h:57-62` |
| Mutex/lock protects shared queue | Met | `src/threadpool.h:26`, `src/threadpool.h:38-45`, `src/threadpool.h:63-67` |
| Condition variable synchronizes worker threads | Met | `src/threadpool.h:27`, `src/threadpool.h:39-41`, `src/threadpool.h:68`, `src/threadpool.h:77` |
| Explicit `std::promise` object usage | Met | `src/game.cpp:227-241` |
