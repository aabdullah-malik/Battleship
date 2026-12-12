# Battleship Simulator

A console-based Battleship game written in C++ as a first-semester Programming Fundamentals project at FAST-NUCES Islamabad in Fall 2025. Play against the computer or another player, with colored ASCII boards, scoring, and a file-based leaderboard.

## Features

- **Two modes:** Player vs Computer and Player vs Player
- **10x10 grid** with the standard fleet: Aircraft Carrier (5), Battleship (4), Destroyer (3), Submarine (3), Patrol Boat (2)
- **Ship placement:** manual (horizontal or vertical) or random, with validation for overlaps and board boundaries
- **Attack rules:** each turn gives (number of ships + 1) shots; already-attacked cells can't be chosen again
- **Scoring:** +10 per hit, -1 per miss
- **Visual feedback:** red `X` for a hit, grey `O` for a miss, sunk ships highlighted in pink
- **Leaderboard:** top 10 scores saved to a text file, with a reset option
- **Menus:** main menu, in-game instructions, mode selection

## Requirements

- **Windows** (uses `windows.h`, `conio.h` and `system("CLS")` for colors and screen clearing)
- A C++ compiler such as g++ (MinGW) or MSVC

## Build and Run

```bash
g++ battleship.cpp -o battleship.exe
./battleship.exe
```

Run it in a real console window (Command Prompt, PowerShell or Windows Terminal) so the colors render.

## How to Play

1. Choose **Start New Game** from the main menu and enter your name.
2. Pick a mode: vs Computer or vs Player.
3. Place your five ships manually (row, column, orientation) or choose random placement.
4. Take turns entering a row and column to fire.
5. Sink every enemy ship to win. Final scores decide the result and feed the leaderboard.

## Project Structure

Everything lives in a single source file:

| Area | Functions |
|---|---|
| Board | `initializeBoard`, `clearBoard`, `printBoard`, `printGameBoard` |
| Placement | `setCustomShips`, `setRandomShips` |
| Game modes | `vsComputer`, `vsPlayer` |
| Attacks | `playerAttack`, `computerAttack` |
| Scoring | `updateScore`, `displayResult` |
| Leaderboard | `leaderBoard`, `showLeaderboard`, `updateLeaderBoard`, `resetLeaderBoard` |
| UI | `showGameMenu`, `clearScreen`, `setColor` |

## Known Limitations

- Windows only
- Computer attacks are random (no targeting strategy)
- Single-file implementation using only concepts covered in the course (arrays, functions, file handling)


