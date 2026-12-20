#include "../Source/MazeGenerator.h"
#include "../Source/DFSBaseline.h"
#include <iostream>

using namespace std;


// helper function

void dfs(int row, int col, vector<bool>& visited, const Maze& maze){
    int index = row * 3 + col;

    visited[index] = true;

    // check if bottom neighbor is reachable
    if (row + 1 < 3){
        if (maze.hasWall(row, col, 'B') == false){
            int below = (row + 1) * 3 + col;

            if (visited[below] == false){
                dfs(row + 1, col, visited, maze);
            }
        }

    }
    // check if top neighbor is reachable
    if (row - 1 >= 0){
        if (maze.hasWall(row, col, 'T') == false){
            int above = (row - 1) * 3 + col;

            if (visited[above] == false){
                dfs(row - 1, col, visited, maze);
            }
        }

    }

    // check if right neighbor is reachable
    if (col + 1 < 3){
        if (maze.hasWall(row, col, 'R') == false){
            int right = row * 3 + (col + 1);

            if (visited[right] == false){
                dfs(row, col + 1, visited, maze);
            }
        }

    }

    // check if left neighbor is reachable
    if (col - 1 >= 0){
        if (maze.hasWall(row, col, 'L') == false){
            int left = row * 3 + (col - 1);

            if (visited[left] == false){
                dfs(row, col - 1, visited, maze);
            }
        }

    }
}

int main(){
    // creating the generator
    MazeGenerator generator(3,3);

    // generating a random maze
    Maze maze = generator.generate(42);

    cout << "Maze generated successfully!" << endl;


    // counting the number of open passages going horizontally in the maze
    int horizontal = 0;
        for(int row = 0; row < 3; row++){
            for(int col = 0; col < 2; col++){
                if(maze.hasWall(row,col,'R') == false){
                    horizontal = horizontal + 1;
                }
            }
        }

        cout << "Horizontal passages: " << horizontal << endl;

    // counting the number of open passages going vertically in the maze
    int vertical = 0;
        for(int row = 0; row < 2; row++){
            for(int col = 0; col < 3; col++){
                if(maze.hasWall(row,col,'B') == false){
                    vertical = vertical + 1;
                }
            }
        }

        cout << "Vertical passages: " << vertical << endl;

    
    

    int total = horizontal + vertical;
    
    // checking if the maze has exactly 8 open passages
    if(total == 8)
    {
        cout << "Test 1 Passed" << endl;
    }
    else 
    {
        cout << "Test 1 Failed" << endl;
    }


    // Test 2: check if the maze is fully connected using DFS

    vector<bool> visited(9, false);

    // start DFS at the beginning
    dfs(0, 0, visited, maze);

    // counting the number of visited cells

    int count = 0;

    for (int i = 0; i < 9; i++){
        if (visited[i] == true){
            count++;
        }
    }

    if(count == 9){
        cout << "Test 2 Passed" << endl;
    }
    else {
        cout << "Test 2 Failed" << endl;
    }

    DFSBaseline baseline(3, 3);

    if (baseline.connected(0, 0, 2, 2, maze)) {
        cout << "Test 3 Passed" << endl;
    }
    else {
        cout << "Test 3 Failed" << endl;
    }

    return 0;





}