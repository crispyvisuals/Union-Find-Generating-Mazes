#ifndef Maze_H
#define Maze_H

#include <vector>
#include <stdexcept>

class Maze {
private:
    int rows;
    int cols;

    struct Cell {
        bool top_wall;
        bool bottom_wall;
        bool left_wall;
        bool right_wall;
    };

    std::vector<Cell> cells;

    int getIndex(int row, int col) const {
        return row * cols + col;
    }

public:
    Maze(int r, int c) {
        rows = r;
        cols = c;

        int n = rows * cols;
        cells.resize(n);

        for (int i = 0; i < n; i++) {
            cells[i].top_wall = true;
            cells[i].bottom_wall = true;
            cells[i].left_wall = true;
            cells[i].right_wall = true;
        }
    }

    void removeWall(int r1, int c1, int r2, int c2) {
        if (r1 < 0 || r1 >= rows || c1 < 0 || c1 >= cols ||
            r2 < 0 || r2 >= rows || c2 < 0 || c2 >= cols) {
            throw std::out_of_range("Cell is outside the maze");
        }

        int first = getIndex(r1, c1);
        int second = getIndex(r2, c2);

        if (r1 == r2 && c2 == c1 + 1) {
            cells[first].right_wall = false;
            cells[second].left_wall = false;
        }
        else if (r1 == r2 && c2 == c1 - 1) {
            cells[first].left_wall = false;
            cells[second].right_wall = false;
        }
        else if (c1 == c2 && r2 == r1 + 1) {
            cells[first].bottom_wall = false;
            cells[second].top_wall = false;
        }
        else if (c1 == c2 && r2 == r1 - 1) {
            cells[first].top_wall = false;
            cells[second].bottom_wall = false;
        }
        else {
            throw std::invalid_argument("Cells must be neighbors");
        }
    }
    bool hasWall(int row, int col, char direction) const {
        if (row < 0 || row >= rows || col < 0 || col >= cols){
            throw std::out_of_range("Cell is outside the maze");
        }
        int cell = getIndex(row, col);
        if(direction == 'T'){
            return cells[cell].top_wall;
        }
        else if (direction == 'B'){
            return cells[cell].bottom_wall;
        }
        else if (direction == 'L') {
            return cells[cell].left_wall;
        }
        else if (direction == 'R') {
            return cells[cell].right_wall;
        }

        throw std::invalid_argument("Invalid wall direction");
    
    }

    
};

#endif
