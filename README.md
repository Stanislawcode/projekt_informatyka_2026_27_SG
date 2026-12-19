# Projekt_informatyka

## Autor: 
Stanisław Gospodarczyk
Laboratorium informatyki 2026/27

# Arkanoid

A simple Arkanoid game written in C++ with SFML 3.
Move the paddle, bounce the ball and destroy all the bricks.

## How to build (first time)

### What you need

- A C++ compiler (for example g++ from MSYS2/MinGW)
- [CMake](https://cmake.org/download/) 3.20 or newer
- Git
- Internet connection (CMake downloads SFML 3.1.0 and Catch2 for you)

### Steps

Open a terminal in the project folder (the one with `CMakeLists.txt`) and run:

```
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

The first build takes a few minutes, because SFML is downloaded and compiled too.
Later builds are much faster.

The `build` folder is created for you, so it is not stored in git.

### Run the game

```
cd build
.\Arkanoid.exe
```

Run it from inside the `build` folder. The game looks for `assets/arial.ttf`
(the font), and the build copies the `assets` folder there automatically.

## Controls

| Key | Action |
|---|---|
| W / S or Up / Down | Move in the menu |
| Enter | Choose a menu item |
| A / D | Move the paddle left / right |
| Space | Launch the ball |
| P | Save the game |
| Esc | Go back to the menu |

## What the game has

- **Menu** with: New game, Load game, Exit
- **Ball on the paddle:** the ball sits on the paddle until you press Space
- **Bricks:** 6 columns x 8 rows. The colour shows how many hits a brick needs:
  blue = 3, yellow = 2, red = 1
- **Points:** every destroyed brick gives 10 points per hit point it had.
  The score is shown in the top right corner
- **Lives:** shown as red dots in the top left corner. You lose one when the ball falls down. Player gets 4 lives, 3 are shown as dots
- **The ball speeds up** every time a brick is destroyed
- **Next level:** when all bricks are gone a new board appears.
  The score and the ball speed carry over to the next level
- **Game over:** when you run out of lives the game starts again with a fresh score
  and the starting ball speed
- **One save file:** press P while playing to save, choose "Load game" in the menu to continue

### Save file

The game is saved to a single text file called `zapis.txt`, in the folder you started the game from
(normally `build`). Saving again overwrites it. It stores:

- paddle position
- ball position and speed
- lives and score
- every brick that is left (position, hit points, points)

## Tests

The tests use Catch2 and are built together with the game. After building, run:

```
ctest --test-dir build --output-on-failure
```

## Project layout

```
assets/    font used by the game
game/      main.cpp, game, menu and world (game logic)
object/    ball, brick, paddle, player, window and game state (save/load)
include/   all header files
tests/     unit tests
```
