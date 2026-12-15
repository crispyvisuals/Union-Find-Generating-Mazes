
#include "../Source/DFSBaseline.h"
#include <iostream>

using namespace std;

int main() {

    // Create a DFS baseline generator
    DFSBaseline generator(3, 3);

    // Generate a maze using a fixed random seed
    Maze maze = generator.generate(42);

    cout << "DFS Maze generated successfully!" << endl;

    // Count open horizontal passages
    int horizontal = 0;

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 2; col++) {
            if (!maze.hasWall(row, col, 'R')) {
                horizontal++;
            }
        }
    }

    // Count open vertical passages
    int vertical = 0;

    for (int row = 0; row < 2; row++) {
        for (int col = 0; col < 3; col++) {
            if (!maze.hasWall(row, col, 'B')) {
                vertical++;
            }
        }
    }

    int total = horizontal + vertical;

    cout << "Horizontal passages: " << horizontal << endl;
    cout << "Vertical passages: " << vertical << endl;
    cout << "Total passages: " << total << endl;

    // Test 1: A perfect 3x3 maze has 8 passages
    if (total == 8) {
        cout << "Test 1 Passed" << endl;
    }
    else {
        cout << "Test 1 Failed" << endl;
    }

    // Test 2: Every cell should be reachable
    DFSBaseline checker(3, 3);

    if (checker.connected(0, 0, 2, 2, maze)) {
        cout << "Test 2 Passed" << endl;
    }
    else {
        cout << "Test 2 Failed" << endl;
    }

    return 0;
}
