
#include "../Source/Maze.h"
#include <iostream>

using namespace std;

int main() {
    Maze maze(3, 3);

    // Test 1: All walls should initially exist
    if (maze.hasWall(0, 0, 'R') && maze.hasWall(0, 0, 'B')) {
        cout << "Test 1 passed!" << endl;
    }
    else {
        cout << "Test 1 failed!" << endl;
    }

    // Test 2: Remove the wall between two horizontal neighbors
    maze.removeWall(0, 0, 0, 1);

    if (!maze.hasWall(0, 0, 'R') && !maze.hasWall(0, 1, 'L')) {
        cout << "Test 2 passed!" << endl;
    }
    else {
        cout << "Test 2 failed!" << endl;
    }

    // Test 3: Remove the wall between two vertical neighbors
    maze.removeWall(0, 0, 1, 0);

    if (!maze.hasWall(0, 0, 'B') && !maze.hasWall(1, 0, 'T')) {
        cout << "Test 3 passed!" << endl;
    }
    else {
        cout << "Test 3 failed!" << endl;
    }

    // Test 4: Non-neighboring cells should be rejected
    try {
        maze.removeWall(0, 0, 2, 2);
        cout << "Test 4 failed!" << endl;
    }
    catch (const invalid_argument&) {
        cout << "Test 4 passed!" << endl;
    }

    return 0;
}
