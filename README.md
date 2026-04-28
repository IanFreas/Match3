# Terminal Match 3

A cross-platform terminal-based Match 3 game written in C23. 

## Features
* **C23 Standard**: Utilizes modern C features like `constexpr` and native `bool`.
* **Cross-Platform**: Supports Windows, Linux, and macOS via OS-specific terminal handling.
* **Visuals**: Uses ANSI escape codes for coloring 'R', 'G', and 'B' cells, and highlights the active cursor.
* **Wrap-around Navigation**: Moving off the edge of the board seamlessly teleports you to the opposite side.

## Rules & Logic
* **Grid**: 10x10.
* **Win Condition**: Make 10 matches of 3 or more.
* **Controls**: 
    * **Arrow Keys**: Move the cursor. Navigation wraps around the edges.
    * **Spacebar**: Select a character.
    * **Arrow Keys (while selected)**: Swap the selected character with an adjacent one.
    * **Q**: Quit the game.
* **Match Logic**: Swapping two adjacent cells will check for a match. If a horizontal or vertical match of 3 or more is found, the cells are cleared, everything above them falls down, and new random characters fill the empty spaces at the top. If no match is made, the swap reverts.

## Building and Running (using Clang)

```bash
mkdir build
cd build
cmake .. -G Ninja -DCMAKE_C_COMPILER=clang # if on windows
cmake .. -DCMAKE_C_COMPILER=clang-22
cmake --build .
./match3   # (or .\match3.exe on Windows)


#debug compile
cmake .. -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=clang-22
lldb match3
