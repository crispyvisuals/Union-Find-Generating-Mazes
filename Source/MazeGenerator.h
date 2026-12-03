
#ifndef MAZEGENERATOR_H
#define MAZEGENERATOR_H

#include "Maze.h"
#include "UnionFind.h"
#include <vector>
#include <algorithm>
#include <random>

class MazeGenerator {
private:
    int rows;
    int cols;
    struct Wall {
        int cell1;
        int cell2;
    };
    
    std::vector<Wall> createWalls() {
        std::vector<Wall> walls;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {

                int current = r * cols + c;

                
                if (c + 1 < cols) {
                    int right = current + 1;
                    walls.push_back({current, right});
                }

                
                if (r + 1 < rows) {
                    int below = current + cols;
                    walls.push_back({current, below});
                }
            }
        }

        return walls;
    }



public:
    MazeGenerator(int r, int c) {
        rows = r;
        cols = c;
    }

    Maze generate() {
        
        Maze maze(rows, cols);

        
        UnionFind uf(rows * cols);

        
        std::vector<Wall> walls = createWalls();

        
        std::random_device rd;
        std::mt19937 gen(rd());
        std::shuffle(walls.begin(), walls.end(), gen);

        
        for (Wall wall : walls) {

            
            if (!uf.connected(wall.cell1, wall.cell2)) {

                
                int r1 = wall.cell1 / cols;
                int c1 = wall.cell1 % cols;

                int r2 = wall.cell2 / cols;
                int c2 = wall.cell2 % cols;

                
                maze.removeWall(r1, c1, r2, c2);

                
                uf.unite(wall.cell1, wall.cell2);
            }
        }

        return maze;
    }

};

#endif
