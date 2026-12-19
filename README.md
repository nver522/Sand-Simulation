# Sand Simulation

A falling sand simulation in C++. Sand builds up into mounds, water levels out to fill containers, and sand sinks through water.

Built with [raylib](https://www.raylib.com/).

<img src="docs/shot-3.webp" alt="Water dropped next to the sand pile, spreading across the bottom" width="100%">

## Building

On Windows, the project is a Visual Studio 2022 solution that gets raylib through [vcpkg](https://vcpkg.io/).

1. Install raylib with vcpkg and integrate it with Visual Studio:

   ```bash
   vcpkg install raylib:x64-windows
   vcpkg integrate install
   ```

2. Open `sand_simulation/sand_simulation.sln`, pick the x64 configuration and press F5 to build and run.

## Controls

- Left mouse places the selected material
- Right mouse or `Q` erases
- `1`, `2` and `3` select sand, wall and water
- `I` and `O` set the brush size to 3 × 3 or 1 × 1
- `C` clears the grid
