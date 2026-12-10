# Hangman: Algorithmic Edition (C++ / C++/CLI Windows Forms)

Desktop implementation of **Hangman ("Виселица")** built in Visual Studio Community using native ISO C++17 (`HangmanCore::GameEngine`) paired with C++/CLI and .NET Framework 4.8 Windows Forms (`HangmanApp`).

## Quick Start

### Option A — Run the compiled game immediately
Double-click `x64\Release\HangmanGame.exe`.  
Required folders `data\` and `resources\` are already copied next to the executable.

### Option B — Open and build in Visual Studio Community
1. Open `HangmanGame.sln` in Visual Studio Community (requires the **Desktop development with C++** workload with **C++/CLI support for build tools** and **.NET Framework 4.8 targeting pack**).
2. Select **`Release`** and **`x64`**.
3. If opening on **Visual Studio 2022** (instead of VS 2026 / toolset `v145`), right-click the **HangmanGame** project in Solution Explorer → **Retarget Projects** (or open *Properties → General → Platform Toolset* and select **`v143`**).
4. Press **Ctrl+Shift+B** to build and **Ctrl+F5** to run.

## Controls & Shortcuts
- **Mouse:** Click letters on the on-screen 3-row QWERTY keyboard.
- **Keyboard:** Press `A`–`Z` to guess a letter.
- **`F1` / Hint:** Dequeue the next staged clue from the circular FIFO `HintQueue` (up to 4 clues, ending with a letter reveal, `−25` pts).
- **`Ctrl+Z` / Undo:** Pop the latest move snapshot from the LIFO `MoveStack` (up to 2 undos per round, `−15` pts).
- **`Esc` / Pause:** Pause or resume the countdown timer (hides tiles with `?` anti-peek overlay).

## Project Structure
- `HangmanGame.sln` — Visual Studio solution file.
- `HangmanGame/` — Project configuration (`.vcxproj`, `.vcxproj.filters`), native engine (`GameEngine.h`, `GameEngine.cpp`), WinForms UI (`UiTheme.h`, `MainMenuForm.h`, `GameForm.h`, `ResultForm.h`, `RulesForm.h`, `SettingsForm.h`, `RecordsForm.h`, `AlgoStatsForm.h`, `Program.cpp`), original `resources/` (PNGs + PCM WAV sounds), and `data/`.
- `x64/Release/` — Standalone compiled `HangmanGame.exe` with copied `data/` and `resources/`.
- `diagrams/` — Editable `.drawio` files (open at https://app.diagrams.net) with rendered exports:
  - `Flowchart_2_Hangman_Game.{drawio,png,pdf,svg}` — Actual Hangman algorithm flowchart.
  - `Flowchart_1_Cafe_Order.{drawio,png,pdf,svg}` — Bonus Practical Assignment-1 flowchart (Topic №4: Cafe).
  - `Screen_Transitions_Diagram.{drawio,png,svg}` — Navigation & finite-state map.
  - `Interface_Mockups.{drawio,png,svg}` — Wireframe layouts for all screens.
- `screenshots/` — Live captures of all 7 implemented Windows Forms (9 visual states).
- `docs/` — Research-Oriented Study paper:
  - `ROS_Hangman_Game_Project.pdf` — Final formatted PDF (Times New Roman 12 pt, 2.0 line spacing, 2.54 cm margins, bottom-centered page numbers).
  - `ROS_Hangman_Game_Project.html` — Editable HTML source for quick updates (re-export via browser Print → Save as PDF with margins = Default / None respecting `@page`).

## Course Concepts Covered (Lectures 2–14)
1D/2D arrays · `if`/`switch`/loops · functions & string sanitization · null-safe pointers, references & `new[]`/`delete[]` · recursion · singly linked list (`LogNode*`) · Linear & Binary Search · Bubble, Insertion, Selection, Merge & Shell Sort (with comparison counts) · array LIFO `MoveStack` · circular FIFO `HintQueue` · CSV, TXT, `ios::app` log & `ios::binary` stats I/O with recovery & `tellg()` · separate-chaining `LetterHashTable` & `std::unordered_map` · `WordBST` · unweighted graph BFS & DFS · weighted graph Dijkstra shortest path (drawn live in **Algorithms Inspector**).

## Before Submitting
- **Students:** Yerakhan Arsen, Bayanbaev Olzhas
- **Instructor:** Maken Marzhan
- **University:** Kenzhegali Sagadiyev University of International Business (UIB)
- `data/records.csv` ships with 6 labeled sample baseline entries (`Amina`, `Timur`, `Dana`, `Miras`, `Sara`, `Ali`) so sorting and searching can be demonstrated right away; use **Clear Records** inside the Leaderboard screen to reset them.
- Appendix G of the ROS paper contains an intentionally blank playtesting/survey sheet for recording responses from 3–5 peer users during evaluation.
