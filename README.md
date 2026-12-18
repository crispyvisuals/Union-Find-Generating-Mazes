# Union-Find Maze Generator
## Project Overview
 This project generates perfect mazes using two different approaches, a Union-Find advanced data structure and Depth-First Search (DFS) as the baseline. A perfect maze is a maze where all cells are reachable from every other cell and has no loops. The goal is to compare performance of the two structures when randomly generating mazes of different sizes. 
 
## Data Structures
### Union-Find
Our main implementation uses Union-Find, a data structure that helps to keep track of connected maze cells. When generating a maze a wall is only removed if two cells that seperates it are not already connected.
Functions/Methods of Union-Find:
- **Find**-Determines which connected component a cell belongs to
- **Union**-Combines two connected components
- **Path Compress**-Makes future find operations even faster
- **Union By Size**-Keeps structure efficient by combining smaller sets into larger sets

### DFS 
We implemented DFS as a baseline to compare against Union-Find. This approach searches through the existing maze to determine whether two cells are already connected before removing a wall.

DFS is also used to solve the maze. In a seperate DFS algorithm solves the generated maze. It does this by finding a path from the top-left entrance to the bottom-right exit.

## How to Build
This project is entirely C++ and compiled and ran with g++. All the code is downloadable through this repisitory.
### Run Demo
From the main project directory run:
`g++ -std=c++11 Source/main.cpp -o Tests/output/maze_demo`
`./Tests/output/maze_demo`

This generates a maze using Union-Find and uses DFS to find a path entrance to exit, and print that path with the the indices of the maze.
### Run Benchmark
From the main project directory run: 
`g++ -std=c++11 Bench/benchmark.cpp -o Bench/output/benchmark`
`./Bench/output/benchmark`

The benchmark compares Union-Find and DFS in how long it takes to generate a maze with the same seed across four maze sizes and records the average time to execute then outputs to terminal but also to a CSV file.

### Run any Test
From the main project directory run: 
`g++ -std=c++11 tests/[TEST_FILE_NAME.cpp] -o [TEST_FILE_NAME]`
`./[TEST_FILE_NAME]`

You can test any test file using the template above, it will tell you if each file passes tests that make sure the code is working correctly.

## Example
From the main project directory run:
`g++ -std=c++11 Source/main.cpp -o Tests/output/maze_demo`
`./Tests/output/maze_demo`

It will output an random Union-Find generated maze and output the DFS solving path:
![Generated Maze](Source/output/Main.png)

## Project Structure
- Source/ - Main implementation files
- Tests/ - Checks for data structures and algorithms
- Bench/ - The benchmark program and results