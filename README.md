# Tetris (C++ / wxWidgets)

A classic Tetris desktop game built in C++17 using the wxWidgets GUI framework.

## Features
* 10x20 game grid with block collision detection and full line clearing.
* Side panel displaying current score and a preview of the next 3 upcoming pieces.
* WASD and Arrow key controls.
* Start and restart game controls.

## Controls
* **A / Left Arrow**: Move left
* **D / Right Arrow**: Move right
* **W / Up Arrow**: Rotate piece
* **S / Down Arrow**: Soft drop

## Requirements
* C++17 compiler
* CMake (3.16+)
* wxWidgets 3.x development packages

## Build & Run

```bash
cmake -B build
cmake --build build
./build/tetris
