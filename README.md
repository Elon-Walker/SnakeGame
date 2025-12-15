# Snake Game (C-style with EasyX)

This project is a classic Snake game implemented using C-style
programming and compiled with C++ in order to support the EasyX graphics
library. It is intended as an undergraduate course project and
programming practice example.

The game provides a graphical user interface, multiple game modes,
background music, sound effects, and a persistent leaderboard.

------------------------------------------------------------------------

## Features

-   EasyX-based graphical interface
-   Strict C-style coding (structs, functions, arrays)
-   Three game modes:
    -   Normal mode
    -   Fast mode (speed increases with score)
    -   No-wall mode (snake wraps around screen)
-   Real-time keyboard control (W / A / S / D)
-   Pause and resume functionality
-   Background music and sound effects
-   Top 5 leaderboard saved locally

------------------------------------------------------------------------

## Development Environment

-   Operating System: Windows 10 / 11
-   IDE: Microsoft Visual Studio 2022
-   Language: C-style code compiled as C++
-   Graphics Library: EasyX
-   Audio: Windows Multimedia API (winmm)

------------------------------------------------------------------------

## Project Structure

    SnakeGame/
    ├── main.cpp
    ├── snake.cpp
    ├── score.cpp
    ├── snake.h
    ├── score.h
    ├── score.txt
    ├── bgm.wav
    └── README.md

Note: `score.txt` will be created automatically after the first game
run.

------------------------------------------------------------------------

## How to Build and Run

1.  Install EasyX for Visual Studio 2022\
    https://easyx.cn

2.  Open Visual Studio 2022 and create a new Console Application project

3.  Add all `.cpp` and `.h` files to the project

4.  Set the project character set to Multi-Byte Character Set

5.  Place `bgm.wav` in the same directory as the executable\
    (usually `x64/Debug`)

6.  Build and run the project (F5)

------------------------------------------------------------------------

## Game Controls

-   W: Move up
-   S: Move down
-   A: Move left
-   D: Move right
-   P: Pause / Resume
-   ESC: Exit current game

Menu and Game Over screen: - 1 / 2 / 3: Select game mode - R: Restart
game - M: Return to menu - ESC: Quit game

------------------------------------------------------------------------

## Leaderboard

The game maintains a Top 5 leaderboard stored in `score.txt`.

After each game: - The current score is added to the leaderboard -
Scores are sorted in descending order - Only the top 5 scores are kept

File operations are implemented using safe functions such as `fopen_s`
and `fscanf_s`.

------------------------------------------------------------------------

## Notes

-   EasyX requires C++ compilation; however, the code strictly follows C
    programming style
-   No C++ features such as classes or STL containers are used
-   This project is intended for educational purposes only

------------------------------------------------------------------------

## License

Educational use only.
