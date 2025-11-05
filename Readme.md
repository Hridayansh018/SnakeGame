***

# Snake Game in C++

A modern, object-oriented implementation of the classic Snake Game in C++. Designed for clarity, modularity, and ease of extension, this project leverages best practices in class design, function interfaces, and code organization.

## Table of Contents

- [Snake Game in C++](#snake-game-in-c)
  - [Table of Contents](#table-of-contents)
  - [Project Overview](#project-overview)
  - [Folder Structure](#folder-structure)
  - [Key Components](#key-components)
    - [Point.h — 2D Position Class](#pointh--2d-position-class)
      - [Class: `Point`](#class-point)
    - [Food.h — Food Class](#foodh--food-class)
      - [Class: `Food`](#class-food)
    - [Snake.h — Snake Class](#snakeh--snake-class)
      - [Enum: `Direction`](#enum-direction)
      - [Class: `Snake`](#class-snake)
    - [Game.h — Game Manager Class](#gameh--game-manager-class)
      - [Class: `Game`](#class-game)
    - [main.cpp — Entry Point](#maincpp--entry-point)
  - [Game Logic Overview](#game-logic-overview)
  - [Controls](#controls)
  - [How to Build and Run](#how-to-build-and-run)
  - [Extending the Game](#extending-the-game)
  - [Code Quality Notes](#code-quality-notes)

***

## Project Overview

This Snake Game is designed as a **fully object-oriented C++ project**. Each game element (snake, food, board) is encapsulated in its own class, facilitating maintainability and future feature development. The game runs smoothly in the console, supporting both **Arrow Keys** and **WASD** for movement, and leverages Windows console APIs for flicker-free rendering.

***

## Folder Structure

```
snake game/
├── include/
│   ├── Point.h
│   ├── Food.h
│   ├── Snake.h
│   └── Game.h
├── main.cpp
├── Makefile          # Optional, for easy compilation
```

***

## Key Components

### Point.h — 2D Position Class

**Defines the basic 2D coordinate used throughout the game.**

#### Class: `Point`
- **Members:**
    - `int x` — the horizontal coordinate
    - `int y` — the vertical coordinate
- **Constructors:**
    - `Point(int x = 0, int y = 0)` \
      Initializes the point with provided or default (0,0) coordinates.
- **Operators:**
    - `operator== (const Point&)` \
      Compares two points for positional equality.

*Usage*: Used to represent positions for snake segments and food.

***

### Food.h — Food Class

**Controls the spawning and management of food on the board.**

#### Class: `Food`
- **Private Members:**
    - `Point position` — Current food coordinates.
    - `int boardWidth, boardHeight` — Board dimensions for positioning.
- **Public Methods:**
    - `Food(int width, int height)` \
      Constructor, initializes food within the board bounds.
    - `void spawn()` \
      Randomizes the food position, ensuring it appears somewhere within the board.
    - `Point getPosition() const` \
      Returns the food’s current position.
    - `char getSymbol() const` \
      Returns the display symbol for food (“*”).

*Logic*: When the snake eats food, `spawn()` is called to place new food randomly.

***

### Snake.h — Snake Class

**Encapsulates the snake’s properties, movement, and growth.**

#### Enum: `Direction`
Defines possible movement directions: STOP, LEFT, RIGHT, UP, DOWN.

#### Class: `Snake`
- **Private Members:**
    - `Point head` — Current head position.
    - `std::vector<Point> body` — Body (tail) segments.
    - `Direction direction` — Current movement direction.
    - `int boardWidth, boardHeight` — For screen wrapping and boundaries.
    - `bool growing` — Tracks whether the snake should grow.
- **Public Methods:**
    - `Snake(int width, int height)` \
      Initializes snake at board center, sets direction to STOP.
    - `void setDirection(Direction dir)` \
      Changes movement direction, prevents instant turnaround.
    - `Direction getDirection() const`
    - `void move()` \
      Advances the snake. If growing, the tail is kept; otherwise, it is removed.
      Implements screen wrap logic.
    - `void grow()` \
      Flags snake to grow in the next movement.
    - `Point getHead() const`
    - `const std::vector<Point>& getBody() const`
    - `bool checkSelfCollision() const` \
      Checks if the snake’s head overlaps any part of its own body.
    - `char getHeadSymbol() const` — Returns ‘O’
    - `char getBodySymbol() const` — Returns ‘o’

*Core Logic*: The snake is represented by a series of coordinates. Movement is achieved by updating these coordinates according to the chosen direction.

***

### Game.h — Game Manager Class

**Manages the entire game loop, rendering, input, and score.**

#### Class: `Game`
- **Private Members:**
    - `Snake* snake`
    - `Food* food`
    - `int width, height` — Board dimensions
    - `int score` — Player's score
    - `bool gameOver`
    - `HANDLE hConsole` — Windows console handle for rendering/cursor control
    - *Helper Methods*:
        - `setCursorPosition(int x, int y)` — Moves the console cursor to given coordinates.
        - `hideCursor()` — Hides console cursor for aesthetics.

- **Public Methods:**
    - `Game(int w = 20, int h = 17)` \
      Constructor, sets up snake, food and console handle.
    - `~Game()` \
      Destructor, deletes snake and food.
    - `void handleInput()` \
      Reads player input via `_getch()`. Accepts both Arrow keys (special code handling) and WASD; sets snake direction or exits.
    - `void update()` \
      Moves the snake, checks for food collision (grows snake and increases score), and checks for self-collision (ends game).
    - `void render()` \
      Redraws the game board. Uses Windows API to avoid flicker by resetting cursor position instead of clearing the screen.
    - `bool isGameOver() const`
    - `int getScore() const`
    - `void run()` \
      Master game loop: repeatedly render, handle input, update logic; delays at each frame.

*Game Flow*: The game loop continues until `isGameOver()` returns true (on self-collision or pressing X).

***

### main.cpp — Entry Point

**Where the game begins.**

- **Function: `main()`**
    - Seeds the random number generator
    - Creates a `Game` object with desired board size
    - Calls `game.run()` to begin the main game loop

***

## Game Logic Overview

- **Initialization:** Board size and snake start position determined at startup.
- **Input Handling:** Real-time input detection supports both WASD and Arrow keys; prevents reversing directly into tail.
- **Movement:** Snake moves in its specified direction. Board wrapping allows for continuous play.
- **Growth:** Eating food increases the length and score.
- **Collision Detection:** If the head overlaps the tail, the game ends.
- **Rendering:** Console rendering uses cursor repositioning for smooth, flicker-free gameplay.

***

## Controls

- **Arrow Keys / WASD** — Move the snake (Up/Down/Left/Right)
- **X** — Exit the game at any time

***

## How to Build and Run

**Quick Compile (Windows, single directory):**
```sh
g++ -std=c++11 -I./include main.cpp -o SnakeGame.exe
```

**Run the game:**
```sh
./SnakeGame.exe
```

**With Makefile:**  
Use `make` and `make run` if present.

***

## Extending the Game

Due to its OOP design, you can easily add features:
- Add scoreboards, levels, graphics (e.g., using SDL or SFML)
- Implement obstacle management via additional classes
- Add pause/play functionality and menus
- Refactor input and rendering logic into separate modules for cross-platform compatibility

***

## Code Quality Notes

- **Encapsulation:** Each class encapsulates its own attributes and behaviors.
- **Clear Interfaces:** Header files define each class and function interface, aiding reuse.
- **Extensibility:** The separation between logic and rendering means new features are easy to incorporate.
- **Flicker-Free Rendering:** Utilizes Windows Console API for a smooth user experience.

***