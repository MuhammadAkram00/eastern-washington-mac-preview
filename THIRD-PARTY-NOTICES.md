# Third-party components

## Original game model

`src/map.cpp`, `src/map.h`, and `src/travel_history.h` are unchanged copies of
the group project's code at commit
`179fa820374439f1578fb239bbb8ffece0fa52eb`:
https://github.com/extremjaws/CS1121-Final-Project

Credit for those files belongs to the original project contributors. This
repository does not claim exclusive authorship or grant a new license for that
code.

## Qt

The UI dynamically links to Qt Core, Gui, and Widgets. Tests also use Qt Test.
Qt is a separate third-party library; its license is not replaced by this
project's notices. Qt's open-source license information is available at:
https://doc.qt.io/qt-6/licensing.html

Build dependencies are supplied by the Qt installer or your operating system.
The automated packages use the open-source Qt 6.10.3 binaries from download.qt.io.
Qt's license texts are included in `licenses/`. The matching Qt source is
available at https://download.qt.io/official_releases/qt/6.10/6.10.3/single/.

The application source and CMake build are provided in this repository so the
application can be rebuilt against a compatible Qt installation.
