# Union-Find Maze Generator
## Project Overview
 This project generates perfect mazes using two different approaches: a Union-Find advanced data structure and Depth-First Search (DFS) as the baseline. A perfect maze is one where all cells are reachable from every other cell, and there are no loops. The goal is to compare the performance of the two structures when randomly generating mazes of different sizes. 
 
## Data Structures
### Union-Find
Our main implementation uses Union-Find, a data structure that helps track connected maze cells. When generating a maze, we remove a wall only if the two cells it separates are not already connected.
Functions/Methods of Union-Find:
- **Find**-Determines which connected component a cell belongs to
- **Union**-Combines two connected components
- **Path Compress**-Makes future find operations even faster
- **Union by Size**-Keeps the structure efficient by combining smaller sets into larger sets

### DFS 
We implemented DFS as a baseline to compare against Union-Find. This approach searches through the existing maze to determine whether two cells are already connected before removing a wall.

DFS is also used to solve the maze. A separate DFS algorithm solves the generated maze. It does this by finding a path from the top-left entrance to the bottom-right exit.

## How to Build
This project is entirely in C++ and compiled and run with g++. All the code is downloadable through this repository.
### Run Demo
From the main project directory, run:
`g++ -std=c++11 Source/main.cpp -o Tests/output/maze_demo`
`./Tests/output/maze_demo`

This generates a maze using Union-Find, uses DFS to find a path from the entrance to the exit, and prints that path with the maze indices.
### Run Benchmark
From the main project directory, run: 
`g++ -std=c++11 Bench/benchmark.cpp -o Bench/output/benchmark`
`./Bench/output/benchmark`

The benchmark compares Union-Find and DFS by measuring how long it takes to generate a maze with the same seed across four maze sizes, records the average execution time, and outputs it to the terminal and a CSV file.

### Run any Test
From the main project directory, run: 
`g++ -std=c++11 tests/[TEST_FILE_NAME.cpp] -o [TEST_FILE_NAME]`
`./[TEST_FILE_NAME]`

You can test any test file using the template above; it will tell you whether each file passes tests that verify the code works correctly.

## Example
From the main project directory, run:
`g++ -std=c++11 Source/main.cpp -o Tests/output/maze_demo`
`./Tests/output/maze_demo`

It will output a random Union-Find-generated maze and output the DFS solving path:
![Generated Maze](Source/output/Main.png)

## Project Structure
- Source/ - Main implementation files
- Tests/ - Checks for data structures and algorithms
- Bench/ - The benchmark program and results
