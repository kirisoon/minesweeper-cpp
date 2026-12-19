# minesweeper-cpp
Console grid game in C++

My own take on Minesweeper, made in C++ during my first year of Computer Science at Université d'Angers.

It's still a prototype. The mines aren't random yet: you give the program a text file with their positions, and it puts them on the board. It also looks pretty basic for now, just characters in the terminal. But it works, and I'm going to keep improving it.

What it can do
8×8 board with row and column numbers
Mines loaded from a text file (bad lines are skipped)
Numbers showing how many mines are around a cell
Opening an empty cell opens the whole empty area around it (recursion)
Win / lose, and all mines shown at the end
How to play
bash
g++ main.cpp -o minesweeper
./minesweeper

Type the name of the mines file (for example mines.txt), then a row and a column from 1 to 8.

In the mines file, each line is one mine: row column.

1 1

2 3

5 5

What's next

[x] Open empty areas automatically (recursion)

[ ] Random mines

[ ] Flags

[ ] Make it look nicer

[ ] Save the best time

