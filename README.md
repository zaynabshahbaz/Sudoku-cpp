## Sudoku Game(C++ & SFML)
**Group Number: **4
**Team Members:**
- Shifa Eman-       26L_0744
- Zainab Shahbaz-   26L-0774
- Hadia Nadeem-     26L-0777

## Overview
This is a desktop-based 9x9 Sudoku puzzle game developed in **C++** using the **SFML (Simple and Fast Multimedia Library)**. The goal of the game is to fill a 9x9 grid with digits so that each column, each row, and each of the nine 3x3 subgrids contain all digits from 1 to 9 without repetition. The game provides visual feedback, sound effects, hints, scoring, mistake tracking, and a win screen.


## Game Layout
### 1.Main Menu
<img width="1110" height="809" alt="WhatsApp Image 2026-11-25 at 10 41 59 PM" src="https://github.com/user-attachments/assets/b9f6373e-712f-4b2e-b92b-4175a2713f97" />

### 2.Difficulty Selection
<img width="1140" height="802" alt="WhatsApp Image 2026-11-25 at 10 42 16 PM" src="https://github.com/user-attachments/assets/929c2a55-b9f4-4d46-b353-b7a740049fa1" />

### 3. Gameplay Screen
<img width="1127" height="809" alt="WhatsApp Image 2026-11-25 at 10 42 47 PM" src="https://github.com/user-attachments/assets/e12e818f-ea4a-40b5-a849-c81f88758bea" />

### 4. Win Screen
<img width="1124" height="813" alt="WhatsApp Image 2026-11-25 at 10 41 44 PM" src="https://github.com/user-attachments/assets/1b8994a3-d318-49ea-a957-ad7f2f4488cb" />

## Features

- 9 × 9 Sudoku board
- Easy, Medium, and Hard difficulty levels
- Random Sudoku puzzle generation
- Sudoku solution generation
- Fixed cells that cannot be changed
- User-entered numbers
- Mouse-based cell selection
- Number input buttons
- Mistake detection
- Score system
- Hint system
- Reset game option
- New Game option
- Home button
- Correct and incorrect sound effects
- Feedback messages for player actions
- Win screen with score information
- High-score functionality
- Resizable/maximizable game window


### Mouse

- Click a Sudoku cell to select it.
- Click a number button to enter a number.
- Click **Hint** to receive a hint.
- Click **Reset** to reset the current puzzle.
- Click **New Game** to start a new puzzle.
- Click the **Home** button to return to the main menu.

### Difficulty
The player can choose:
- Easy
- Medium
- Hard

## How to Play

1. Start the game from the main menu.
2. Select a difficulty level.
3. Select an empty Sudoku cell.
4. Select a number from the number buttons.
5. The game checks whether the entered number is correct.
6. Correct and incorrect moves are shown through visual feedback and sound effects.
7. The player can use the Hint button when needed.
8. Complete the Sudoku puzzle to reach the win screen.

## Requirements

- Windows operating system
- Visual Studio
- C++ compiler
- SFML 3.1.0
- Required SFML libraries and DLLs
- All project assets included in the repository

## How to Compile and Run

1. Clone or download the repository.
2. Open the Visual Studio solution/project.
3. Make sure SFML is correctly configured.
4. Make sure the required fonts, images, and sound files are located in the correct folders.
5. Build the project in Visual Studio.
6. Run the generated executable.

The required assets must remain in their specified folders so that the game can load them correctly.

## Project Structure

The project contains

- C++ source code for the Sudoku game
- `highscore.txt` file for storing highest score using filehandling
- `assets` folder for images
- `audio` folder for sound effects
- Font files required by the game
- Visual Studio project/configuration files
- README documentation

## Authors
- Hadia
- Zainab
- Shifa






