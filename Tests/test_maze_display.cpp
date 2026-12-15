#include "../Source/MazeGenerator.h"
#include "../Source/MazeDisplay.h"
#include "../Source/DFSBaseline.h"
#include <iostream>

using namespace std;

int main() {

    MazeGenerator generator(3, 3);

    Maze maze = generator.generate(42);

    cout << "Generated Maze:" << endl;

    displayMaze(maze, 3, 3);

    DFSBaseline dfsGenerator(3, 3);

    Maze dfsMaze = dfsGenerator.generate(42);

    cout << "\nDFS Generated Maze:" << endl;

    displayMaze(dfsMaze, 3, 3);
    return 0;
}