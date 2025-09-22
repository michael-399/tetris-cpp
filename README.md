# Tetris Implementation in C++

## Overview
This project is a simplified implementation of **Tetris** written in C++ as part of my university coursework.  
It demonstrates object-oriented programming concepts, memory management, operator overloading, iterators, and linked data structures.

The project includes:
- A `piece` class to represent individual Tetris pieces (rotation, grid representation, ASCII art printing).
- A `tetris` class to represent the game field (insert/add operations, collision detection, iterators, and scoring).
- Custom exception handling (`tetris_exception`).
- ASCII art visualization of the game board.

---

## Features
- Create and manipulate Tetris pieces of different sizes and colors.
- Rotate and cut rows from pieces.
- Insert or add pieces to the Tetris board.
- Collision detection (`containment` function).
- Linked-list based field representation with iterators.
- Scoring mechanism.