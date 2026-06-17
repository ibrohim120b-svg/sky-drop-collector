# Sky Drop Collector - C++/SFML Version

Sky Drop Collector is a small 2D game made with C++ and SFML. Boxes fall from random positions at the top of the screen, and the player moves a basket left and right to catch them before they hit the ground.

## Features

- C++17 project organized with headers and source files
- SFML graphics, window, and system modules
- Real-time player movement with `A`/`D` or arrow keys
- Randomized box spawning with different positions, sizes, colors, speeds, and score values
- Score, lives, level scaling, pause, restart, and game-over state
- Asset-free rendering using SFML shapes

## Files

- `src/main.cpp` starts the game
- `src/Game.cpp` controls the main loop, spawning, scoring, and collision checks
- `src/Player.cpp` handles movement and drawing the basket character
- `src/Box.cpp` handles falling box movement and drawing
- `include/` contains the class declarations

## Controls

- Move: `A`/`D` or left/right arrow keys
- Pause/resume: `Space`
- Restart after game over: `Space`
- Quit: `Escape`

## Build On Windows

Build commands:

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\SkyDropCollector.exe
```

CMake uses an existing SFML installation if one is available. Otherwise, it downloads SFML 2.6.2 during configuration.
