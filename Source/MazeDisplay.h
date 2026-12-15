#ifndef MAZEDISPLAY_H
#define MAZEDISPLAY_H

#include "Maze.h"
#include <iostream>

using namespace std;


void displayMaze(const Maze& maze, int rows, int cols) {

    // Print the top border, leaving an entrance at the first cell
    cout << "    ";
    for (int col = 1; col < cols; col++) {
        cout << "+---";
    }
    cout << "+" << endl;

    // Print each row
    for (int row = 0; row < rows; row++) {

        cout << "|";

        for (int col = 0; col < cols; col++) {

            cout << "   ";

            if (maze.hasWall(row, col, 'R')) {
                cout << "|";
            }
            else {
                cout << " ";
            }
        }

        cout << endl;

        // Print bottom walls
        for (int col = 0; col < cols; col++) {

            // Leave an exit at the bottom of the last cell
            if (row == rows - 1 && col == cols - 1) {
                cout << "+   ";
            }
            else {
                cout << "+";

                if (maze.hasWall(row, col, 'B')) {
                    cout << "---";
                }
                else {
                    cout << "   ";
                }
            }
        }

        cout << "+" << endl;
    }
}

#endif