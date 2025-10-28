# Bridge Crossing Simulator (SFML + CMake)

This project is a C++17 SFML application that visualizes the classic Bridge Crossing puzzle.

## Features
- Backtracking solver (optimal) + Greedy solver (heuristic)
- Animated visualization with torch and persons
- Simple UI controls (Solve backtracking / Solve greedy / Play / Pause / Reset)
- Adjustable playback speed and export final solution to `solution.json`

**Default example**: times = [1, 2, 5, 10] — optimal total time = 17

## Build on Windows (example)

1. Install SFML (follow SFML instructions, e.g. download SFML 2.5.1)
2. Create a build directory and run CMake

```powershell
mkdir build
cd build
cmake .. -DSFML_DIR="C:/Path/To/SFML/lib/cmake/SFML"
cmake --build .
```

If you prefer dynamic linking, copy the SFML DLLs (e.g. sfml-graphics-2.dll, sfml-window-2.dll, sfml-system-2.dll) into the same folder as the produced `.exe`.

## Assets
Place the following files in the `assets/` folder at project root:
- `bridge.png`, `person1.png`, `person2.png`, `torch.png`, `font.ttf`

If assets are missing the program falls back to simple colored shapes and a default system font.

## Creating a distributable .exe bundle
- Build in Release mode, copy the generated `.exe` and the `assets/` folder into a single folder.
- Place any required SFML DLLs alongside the `.exe` (if dynamically linked).

## Controls
- **Space**: Play/Pause animation
- **B**: Solve using Backtracking algorithm
- **G**: Solve using Greedy algorithm
- **R**: Reset animation

## Notes about algorithms
- **Backtracking**: exhaustive search with pruning (prunes branches where partial time >= known best)
- **Greedy**: uses standard two-method heuristic (compare two strategies for moving two slowest people)

See `src/` for implementation.
