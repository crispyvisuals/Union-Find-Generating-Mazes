#ifndef MazeSolver_H
#define MazeSolver_H

#include <vector>
#include "Maze.h"

using namespace std;

class MazeSolver{
    private:
        int rows;
        int cols;



        // finds a path through the maze using dfs
        bool dfs(int row, int col, const Maze &maze, vector<bool>& visited, vector<int>& path){

            // gets the current cell index
            int index = row * cols + col;

            // skips the cells that has been visited already
            if(visited[index] == true){
                return false;
            }

            // makes the current cell as visited and then adds it to the path
            visited[index] = true;
            path.push_back(index);

            // check if we reached the exit cell
            if (row == rows - 1 && col == cols - 1){
                return true;
            }

            
            // checks if dfs can go down
            if (row + 1 < rows){
                if(maze.hasWall(row, col, 'B') == false){
                    if (dfs(row + 1, col, maze, visited, path)){
                        return true;
                    }
                }
            }

            // checks if dfs can go up
            if (row - 1 >= 0){
                if(maze.hasWall(row, col, 'T') == false){
                    if (dfs(row - 1, col, maze, visited, path)){
                        return true;
                    }
                }
            }

            // checks if dfs can go right
            if (col + 1 < cols){
                if(maze.hasWall(row, col, 'R') == false){
                    if (dfs(row , col + 1, maze, visited, path)){
                        return true;
                    }
                }
            }

            // checks if dfs can go left
            if (col - 1 >= 0){
                if(maze.hasWall(row, col, 'L') == false){
                    if (dfs(row, col - 1, maze, visited, path)){
                        return true;
                    }
                }
            }

            
            // removes the current cell if it did not reach the exit
            path.pop_back();



            return false;
        }





        
    public:

    MazeSolver(int rows, int cols){
        this->rows = rows;
        this->cols = cols;
    }

    // solves the maze from the start to the end
    vector<int> solveMaze(const Maze &maze){

        // keeps track of the visited cells
        vector<bool> visited(rows * cols, false);

        // stores the winning path that makes it to the end
        vector<int> path;

        // starts the dfs at the start
        dfs(0, 0, maze, visited, path);


        return path;
    }
};

#endif