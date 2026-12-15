#ifndef DFSBaseline_H
#define DFSBaseline_H

#include <algorithm>
#include <random>
#include <vector>
#include "Maze.h"

using namespace std;


class DFSBaseline {
    private:
        int rows;
        int cols;

        struct Wall {
            int cell1;
            int cell2;
        };

        vector<Wall> createWalls() {
            vector<Wall> walls;

            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {

                    int current = r * cols + c;

                    // Add right neighbor
                    if (c + 1 < cols) {
                        walls.push_back({current, current + 1});
                    }

                    // Add bottom neighbor
                    if (r + 1 < rows) {
                        walls.push_back({current, current + cols});
                    }
                }
            }

            return walls;
        }

        // checks to see if one cell can reach another using depth first search.
        bool dfs(int row, int col, int Targetrow, int Targetcol, const Maze &maze, vector<bool>& visited ){

            // gets the index of the current cell
            int index = row * cols + col;


            // skips the cells that has been visited already
            if (visited[index] == true){
                return false;
            }
            
            // makes the current cell as visited
            visited[index] = true;


            // checks if we are at the target cell
            if (row == Targetrow && col == Targetcol){
                return true;
            }


            // checks if dfs can go down
            if (row + 1 < rows){
                if(maze.hasWall(row, col, 'B') == false){
                    if (dfs(row + 1, col, Targetrow, Targetcol, maze, visited)){
                        return true;
                    }
                }
            }


            // checks if dfs can go up
            if (row - 1 >= 0){
                if(maze.hasWall(row, col, 'T') == false){
                    if (dfs(row - 1, col, Targetrow, Targetcol, maze, visited)){
                        return true;
                    }
                }
            }

            // checks if dfs can go left
            if (col - 1 >= 0){
                if(maze.hasWall(row, col, 'L') == false){
                    if (dfs(row, col - 1, Targetrow, Targetcol, maze, visited)){
                        return true;
                    }
                }
            }

            // checks if dfs can go right
            if (col + 1 < cols){
                if(maze.hasWall(row, col, 'R') == false){
                    if (dfs(row, col + 1, Targetrow, Targetcol, maze, visited)){
                        return true;
                    }
                }
            }

            



            return false;


        }
    
    public:
        DFSBaseline(int rows, int cols){
            this->rows = rows;
            this->cols = cols;
        }


        // Checks if two cells are connected using dfs
        bool connected(int row, int col, int Targetrow, int Targetcol, const Maze &maze){
            vector<bool> visited(rows * cols, false);

            return dfs(row, col, Targetrow, Targetcol, maze, visited);
        }

        Maze generate(unsigned int seed) {

            Maze maze(rows, cols);

            vector<Wall> walls = createWalls();

            // Randomize wall order
            mt19937 gen(seed);
            shuffle(walls.begin(), walls.end(), gen);

            // Process each wall
            for (Wall wall : walls) {

                int r1 = wall.cell1 / cols;
                int c1 = wall.cell1 % cols;

                int r2 = wall.cell2 / cols;
                int c2 = wall.cell2 % cols;

                // Use DFS to check connectivity
                if (!connected(r1, c1, r2, c2, maze)) {

                    maze.removeWall(r1, c1, r2, c2);

                }
            }

            return maze;
        }
};





#endif