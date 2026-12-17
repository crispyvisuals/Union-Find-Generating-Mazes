#include "MazeGenerator.h"
#include "MazeDisplay.h"
#include "MazeSolver.h"

#include <iostream>
#include <vector>

using namespace std;

int main() {
    int rows = 5;
    int cols = 5;

    // Generate a maze using Union-Find
    MazeGenerator generator(rows, cols);
    Maze maze = generator.generate(42);

    cout << "Union-Find Generated Maze:" << endl;
    displayMaze(maze, rows, cols);

    // Solve the maze using DFS
    MazeSolver solver(rows, cols);
    vector<int> path = solver.solveMaze(maze);

    cout << "\nDFS Maze Solver:" << endl;

    if (!path.empty()) {
        cout << "Path found!" << endl;
        cout << "Path: ";

        for (int cell : path) {
            cout << cell << " ";
        }

        cout << endl;
    }
    else {
        cout << "No path found." << endl;
    }

    return 0;
}