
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

    // Test 2: Every cell must be connected to every other cell
    DFSBaseline checker(3, 3);
    
    bool allConnected = true;

    for (int r1 = 0; r1 < 3; r1++) {
        for (int c1 = 0; c1 < 3; c1++) {
            for (int r2 = 0; r2 < 3; r2++) {
                for (int c2 = 0; c2 < 3; c2++) {

                    if (!checker.connected(r1, c1, r2, c2, maze)) {
                        allConnected = false;
                    }
                }
            }
        }
    }

    if (allConnected) {
        cout << "Test 2 Passed" << endl;
    }
    else {
        cout << "Test 2 Failed" << endl;
    }

    return 0;
}
