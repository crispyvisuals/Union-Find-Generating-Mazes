#include <iostream>
#include "../Source/MazeSolver.h"
#include "../Source/MazeGenerator.h"
#include <vector>

using namespace std;

int main() {

    // generate a 3x3 maze
    MazeGenerator generator(3, 3);
    Maze maze = generator.generate(42);

    // solve the maze
    MazeSolver solver(3, 3);
    vector<int> path = solver.solveMaze(maze);

    // test 1: Path starts at cell 0

    if (!path.empty() && path.front() == 0){
        cout << "Test 1 Passed" << endl;
    }
    else {
        cout << "Test 1 Failed" << endl;
    }


    // test 2: Path ends at cell 8
    if (!path.empty() && path.back() == 8){
        cout << "Test 1 Passed" << endl;
    }
    else {
        cout << "Test 1 Failed" << endl;
    }


    // displaying the successful path
    cout << "Path found: ";

    for (int i = 0; i < path.size(); i++){
        cout << path[i] << " ";
    }

    cout << endl;







}