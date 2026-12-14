# Eastern Washington — C++ UI Preview

A personal desktop travel UI prototype by Muhammad Akram, based on the group's
[CS1121 Final Project](https://github.com/extremjaws/CS1121-Final-Project).
The interface and travel logic are C++17. Qt Widgets provides the desktop UI on
**Windows, Linux, and macOS**; no Objective-C++, browser, or web server is needed.

This is a separate personal repository. It does not modify or create pull requests
in the group project. The repository URL retains its original `mac-preview` name,
but the current UI builds on all three desktop platforms.

## Try a prebuilt app

Open [Build and test](https://github.com/MuhammadAkram00/eastern-washington-mac-preview/actions/workflows/desktop.yml),
select a successful run for the latest commit, and download the artifact for your
operating system. Artifact downloads require signing into GitHub.

- **Windows x64:** extract the downloaded artifact, then extract its ZIP. Run
  `bin/eastern-washington.exe` and keep all bundled DLLs and folders beside it.
- **Linux x64:** extract the downloaded artifact, then its `.tar.gz`. Run
  `./bin/eastern-washington` from the extracted package. Packages are built on
  Ubuntu 22.04; other distributions need compatible system graphics libraries.
- **macOS:** extract the downloaded artifact and its `.tar.gz`, then open
  `eastern-washington.app`. The artifact name identifies the CPU architecture.

These are development builds, not signed or notarized installers. Keep the
package together when sharing it; the Qt runtime is included. Source builds
below are available if no suitable artifact is available for your system.

## Build from source

Requires a C++17 compiler, **CMake 3.21+**, and **Qt 6.5+ Widgets**. Tests also use
Qt Test, supplied with the normal Qt base development installation. The workflow
uses Qt 6.10.3. Get the source:

```sh
git clone https://github.com/MuhammadAkram00/eastern-washington-mac-preview.git
cd eastern-washington-mac-preview
```

### Windows

Install Visual Studio 2022 with **Desktop development with C++**, CMake, and the
matching **Qt 6 MSVC 2022 64-bit** kit from the Qt installer. In a Developer
PowerShell for Visual Studio:

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.10.3/msvc2022_64"
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
cmake --install build --config Release --prefix "$PWD/dist"
.\dist\bin\eastern-washington.exe
```

Adjust the Qt path for your installation. `build.ps1 -QtPath C:/Qt/6.10.3/msvc2022_64`
is also available for building and packaging. A MinGW Qt kit requires the
matching MinGW compiler, rather than the Visual Studio generator.

### Linux (Ubuntu/Debian)

Install the compiler and Qt development packages, then build:

```sh
sudo apt update
sudo apt install build-essential cmake qt6-base-dev libgl1-mesa-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/eastern-washington
```

Qt must be at least 6.5. On older distributions whose packages provide an older
Qt, install a newer desktop kit with the Qt installer and add
`-DCMAKE_PREFIX_PATH=/path/to/Qt/6.10.3/gcc_64` to the configure command.
Use the corresponding compiler, CMake, and Qt packages on other distributions.

### macOS

Install Apple's Command Line Tools or Xcode, CMake, and a Qt 6 macOS desktop kit.
With Homebrew, `brew install cmake qt` supplies the build dependencies:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build --parallel
ctest --test-dir build --output-on-failure
open build/eastern-washington.app
```

With the Qt installer, use your kit path instead, for example
`-DCMAKE_PREFIX_PATH=$HOME/Qt/6.10.3/macos`. `bash build.sh` and `bash test.sh` are
shortcuts for the same CMake commands; pass the Qt prefix to either script when
needed.

## Try the UI

1. Start in Spokane. Select Pullman from Destination or click its map dot.
2. Check the route: Spokane → Oakesdale → Pullman.
3. Click Travel to follow both roads and arrive in Pullman.
4. Click Backtrack once to return to Oakesdale, then again to return to Spokane.
5. Select the current town: Travel is disabled. With no previous towns,
   Backtrack is disabled.

The map, destination picker, shortest-route display, Travel, Backtrack, and recent
history are included. The original terminal game's quest and inventory interfaces
are not part of this preview. Progress lasts for the current session only.

## Testing and packages

CMake/CTest runs the 169 shortest-route checks against an independent
Floyd-Warshall result, along with graphical tests for destination selection,
map clicks, travel, intermediate backtracking, empty history, and all 13 towns.
The graphical tests use Qt's offscreen backend so they can run without a desktop.
Assertions in the original route tests remain enabled in Release builds.

The GitHub Actions workflow configures, compiles, tests, installs the Qt runtime,
and uploads a package on Windows, Linux, and macOS. A failed run does not produce
an app artifact. To package locally:

```sh
cmake --install build --config Release --prefix "$PWD/dist"
```

Keep the entire `dist` directory together. Runtime packaging uses Qt's CMake
deployment helpers; the result still depends on the target operating system's
basic system and graphics libraries.

## Source and credits

The original town graph, World/Dijkstra implementation, and TravelHistory are
group-project code from
[`extremjaws/CS1121-Final-Project` at `179fa820374439f1578fb239bbb8ffece0fa52eb`](https://github.com/extremjaws/CS1121-Final-Project/tree/179fa820374439f1578fb239bbb8ffece0fa52eb).
`src/map.cpp`, `src/map.h`, and `src/travel_history.h` remain unchanged copies of
those files. Credit for that code belongs to the original project contributors.
This repository does not claim exclusive authorship or grant a new license for
that code.

`src/game_window.cpp` draws the map and provides the Qt Widgets interface.
`src/preview_model.cpp` adapts the original model for the controls. Travel calls
World once per road and records intermediate towns. The drawing tables contain
13 town positions and 15 roads; update them if the original graph changes.

See [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md) for the original source and Qt
dependency notices. This personal prototype is available for the group to review
and adopt if they choose.
