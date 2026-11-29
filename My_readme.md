# THE LAST TRAIN (CS-1002 Programming Fundamentals Project)

**Institution:** FAST-NUCES Islamabad 
**Course:** CS-1002 — Programming Fundamentals 
**Student Roll Number:** 26i-0050 
**Language:** C++17 (Procedural Architecture)

---

## 1. Overview
**THE LAST TRAIN** is a turn-based, resource-constrained rescue and escape simulation set inside a 5-floor, 20-room terminal building. The player must navigate across rooms, staircases, windows, locked doors, and lifts while managing **Energy** (0–100) and **Time** (0–50) to complete rescue and security objectives and board the departing train before resources run out.

---

## 2. Directory Structure
```text
PF-Project-TheLastTrain-26i-0050/
├── data/
│   ├── building.txt           # 5-floor ASCII map layout and entity placement
│   └── initial-state.txt      # Starting room, energy, time, score, and initial flags
├── include/
│   ├── constants.h            # Global grid dimensions, limits, symbols, and score constants
│   ├── level.h                # Map parsing, initial-state loader, and entity lookup
│   ├── logger.h               # Save/load state persistence and final session report writer
│   ├── physics.h              # Graph connectivity, traversal validation, resources, inventory
│   ├── simulator.h            # Main game loop and command handlers
│   ├── switches.h             # Lift 1, Lift 2, locked door, fuse panel, and security cabinet logic
│   ├── util.h                 # String comparison, whitespace trimming, and integer clamping
│   └── viewer_iface_core.h    # Console status banner, inventory display, map display, and help
├── src/core/
│   ├── level.cpp
│   ├── logger.cpp
│   ├── main_core.cpp
│   ├── physics.cpp
│   ├── simulator.cpp
│   ├── switches.cpp
│   ├── util.cpp
│   └── viewer_iface_core.cpp
├── out/
│   ├── savegame.txt           # Generated during session via 'save' command
│   └── game_summary.txt       # Generated automatically upon victory or defeat
└── docs/
    ├── README.md
    ├── DESIGN_DOC.md
    └── TEST_PLAN.md
```

---

## 3. Build & Run Instructions

### Prerequisites
- A C++17-compatible compiler (`g++` 9.0 or newer)
- Linux / WSL / macOS / MinGW terminal

### Compilation
From the project root directory (`PF-Project-TheLastTrain-26i-0050`), run:
```bash
mkdir -p out
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```

### Execution
```bash
./last_train
```

---

## 4. Available In-Game Commands
| Command | Arguments | Description |
| :--- | :--- | :--- |
| `move` | `<floor> <room>` | Move to a directly connected room (via Door `D`, Window `W`, Locked Door `L`, Stairs `S1–S3`, Lift 1 `L1`, or Lift 2 `L2`). |
| `inspect` | *(none)* | Inspect the current room to discover clues (`4`, `2`, `7`) and reveal room entities. |
| `collect` | `<symbol>` | Pick up an item in the current room into inventory (max capacity: 8). |
| `use` | `<symbol>` | Use an inventory item (`*` Fuse at Control Panel, `%` Medical Kit on Passenger, `@` Cat Carrier on Cat, `^` Train Key at Train). |
| `unlock` | *(none)* | Enter the 3-digit passcode (`427`) at the Security Cabinet in `F5-R1`. |
| `inventory` | *(none)* | Display all currently carried items and inventory count. |
| `map` | *(none)* | Display the 5-floor building layout and current player position. |
| `save` | *(none)* | Save current game state to `out/savegame.txt`. |
| `load` | *(none)* | Load previously saved game state from `out/savegame.txt`. |
| `help` | *(none)* | Show the list of supported commands and rules. |
| `quit` | *(none)* | Exit the simulation immediately. |

---

## 5. Win & Loss Conditions
- **Victory:** Secure the Stranded Cat (`~`), rescue the Injured Passenger (`!`), unlock the Security Cabinet (`427`) to obtain the Train Key (`^`), and prepare/board the train at `F5-R2` while `Energy > 0` and `Time > 0`.
- **Defeat:** Either `Energy <= 0` or `Time <= 0` before boarding the train.
