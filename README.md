# Eastern Washington — Mac UI Preview

A personal macOS travel UI prototype by Muhammad Akram, based on the group's
[CS1121 Final Project](https://github.com/extremjaws/CS1121-Final-Project).
This is a separate repository; publishing it does not modify the group project.

The preview has a clickable road map, destination picker, shortest-route display,
Travel, Backtrack, and recent travel history. It covers the travel portion only:
the original terminal game's quest and inventory interfaces are not included.

## Build and run

Requires macOS 12 or later and Apple's Command Line Tools or Xcode. No GTK,
Homebrew, or third-party packages are needed. If the compiler is missing, install
the Command Line Tools with `xcode-select --install`.

```sh
git clone https://github.com/MuhammadAkram00/eastern-washington-mac-preview.git
cd eastern-washington-mac-preview
bash build.sh
open build/Eastern-Washington.app
```

You can also double-click the generated app in Finder. This is a local development
build, not a signed or notarized app distribution. Generated apps and binaries
are ignored by Git; source files and build scripts are provided here.

## Try the UI

1. Start in Spokane. Select Pullman from Destination or click its map dot.
2. Check the route: Spokane → Oakesdale → Pullman.
3. Click Travel to follow both roads and arrive in Pullman.
4. Click Backtrack once to return to Oakesdale, then again to return to Spokane.
5. Choose your current town: Travel is disabled. With no previous towns,
   Backtrack is disabled.

Travel calls the original World model once per road, respecting its adjacency
checks. Each intermediate town enters the travel history. Backtrack reverses one
road at a time. Progress is kept in memory for the current session only. Close the
window or press Command-Q to quit.

## Tests

```sh
bash test.sh
```

The tests compare all 169 town-to-town shortest routes with an independent
Floyd-Warshall result, travel each route through the model, reverse recorded
history, and check same-town and invalid moves. The test build uses AddressSanitizer
and UndefinedBehaviorSanitizer.

## Source and credits

The original town graph, World/Dijkstra implementation, and TravelHistory are
group-project code from
[`extremjaws/CS1121-Final-Project` at `179fa820374439f1578fb239bbb8ffece0fa52eb`](https://github.com/extremjaws/CS1121-Final-Project/tree/179fa820374439f1578fb239bbb8ffece0fa52eb).
`src/map.cpp`, `src/map.h`, and `src/travel_history.h` are unchanged copies of
those files. Credit for that code belongs to the original project contributors.
This repository does not claim exclusive authorship or grant a new license for
the group code.

`src/mac_ui.mm` is the separate native AppKit interface, adapted from the local
travel preview with Codex assistance. `Info.plist` and `build.sh` create the Mac
app bundle. The map's drawing tables list 13 town positions and 15 roads; update
them if the original graph changes. Movement and routing use the C++ model.

This personal prototype is available for the group to review and adopt if they
choose. It does not create a pull request in or synchronize changes to the group
repository.
