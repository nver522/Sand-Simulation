# Sand Simulation

A falling-sand sandbox in C++: place sand, water and walls, and watch them settle.

The window is a 200 × 200 grid where every cell is empty, sand, water or wall. A few local rules per cell are enough to make sand pile up into slopes, water level out to fill containers, and sand sink through water.

Built with [raylib](https://www.raylib.com/).

![Sand sliding down a zigzag of ramps drawn from wall cells](docs/shot-1.webp)

| Dropping sand | Dropping water |
|---|---|
| ![A stream of sand building a pile on the right](docs/shot-2.webp) | ![Water dropped next to the sand pile, spreading across the bottom](docs/shot-3.webp) |

## Controls

| Input | Action |
|---|---|
| Left mouse | Place the selected material |
| Right mouse or `Q` | Erase |
| `1` / `2` / `3` | Select sand / wall / water |
| `I` / `O` | Brush size 3 × 3 / 1 × 1 |
| Hold `C` | Clear the grid |

## How it works

Every frame, each cell looks at its neighbours and decides where to move:

- **Sand** falls straight down. If that's blocked it slides diagonally down, trying a random side first. When the cell it moves into holds water, the two swap places, so sand sinks.
- **Water** falls straight down. If that's blocked it moves one cell sideways, trying a random side first, so it levels out evenly and fills whatever container you build.
- **Walls** never move.

The update runs in two phases. First, every grain that moves is written to its new cell in a temporary "set" state (`SETSAND`, `SETWATER`, …). Then a second pass turns those back into normal cells. Without this, a grain moved downward could be picked up again later in the same pass and fall several cells in one frame. Water that sinking sand pushes upward is finished before water moves, so it can flow away instead of riding up a falling stream of sand.

## Code tour

| File | What it does |
|---|---|
| `Cells.cpp` / `Cells.h` | The grid, input handling, drawing and the two-phase update |
| `Sand.cpp` | Sand movement rules |
| `Water.cpp` | Water movement rules |
| `Wall.cpp` | Walls (static) |
| `main.cpp` | Window and main loop |

## Building

The project is a Visual Studio 2022 solution (`sand_simulation/sand_simulation.sln`) that gets raylib through [vcpkg](https://vcpkg.io/).

1. Install vcpkg and hook it into Visual Studio:

   ```bash
   vcpkg install raylib:x64-windows
   vcpkg integrate install
   ```

2. Open `sand_simulation/sand_simulation.sln`, pick the **x64** configuration and press **F5**.

The window is 1400 × 1400, so each cell is 7 × 7 pixels.

### Other platforms

With raylib installed, this should build on Linux (on macOS, change `#include <malloc.h>` in `Cells.cpp` to `<stdlib.h>` first):

```bash
cd sand_simulation/sand_simulation
c++ *.cpp -o sand_simulation -lraylib
```
