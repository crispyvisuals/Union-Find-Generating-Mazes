# Union-Find Maze Generator 

## 1. Project Overview
### Team Members
- Chris Batista | chris.batista@uri.edu
- Jayden Bodson | jayden.bodson@uri.edu

### TA or Instructor Consultation
#### Discussed with Prof. Alvarez
- On Thursday (10/22), after lecture, I (Jayden Bodson) discussed the idea of using union-find to generate and solve mazes with Professor Alvarez. He approved.


### GitHub Repository
- https://github.com/crispyvisuals/Union-Find-Generating-Mazes
## 2. Problem

The main goal of this project is to implement a maze generator using Union-Find, an advanced data structure not covered in class, and then comparing its performance in generating mazes against Depth-First Search (DFS), our baseline and also algorithm used to solve the randomly generated mazes.

For maze generation, an algorithm has to connect a grid of cells while ensuring that the resulting maze is fully connected and does not contain cycles (perfect maze). Simply put, there must be a path between every pair of cells, with no loops.

One challenge for maze generation is determining whether two cells are already connected before removing the wall between them. If you remove a wall between cells that are already connected you create a cycle.

We implemented two data structures to solve the maze generation: Union-Find uses a disjoint-set data structure to efficiently track connected cells. Then the baseline, Depth-First Search which searches and checks whether two cells are already connected before removing a wall.

There is also a DFS maze solver implemented and used in the main demo as well. This finds a path from the entrance in the top left of a maze to the exit in the bottom right of the randomly generated maze.

## 3. Design

### Maze Representation

The maze is represented by a two-dimensional grid of cells, depending on the size given for the maze. Each cell has a top, bottom, left, right wall. At first every wall is present.

Every cell has its own integer index, which is given by its row * 5 + column value. This is useful for the values to be stored and accessed in a one-dimensional vector. The maze generator creates a list of possible walls between the neighboring cells. During this only right and bottom neighbors are considered, this is to ensure that the same wall is not included twice.

The list of candidate walls is shuffled using a random seed, the generator then processes each wall and decides whether to remove it or keep it.

This is the final maze when its all done

<img width="343" height="249" alt="Screenshot 2026-12-20 at 11 33 29 AM" src="https://github.com/user-attachments/assets/aba08c99-80b5-4273-a431-267e6c4de956" />


### Union-Find Generation

This is our primary goal, seeing how efficient we can generate mazes using this advanced structure. The primary algorithm uses Union-Find that has path-compression, and union by size which are the main functions in efficiency. 

Each cell begins as its own seperate set, as the generator processes the shuffled wall list it checks whether two cells on either side of a wall belongs to a different set. If the cells being checked against are already connected, the wall stays. In the other case, if the cells are not connected, then the wall is removed and the two sets are unioned. The process continues until every candidate wall has been considered.

By only removing walls between cells that aren't connected, cycles and loops are avoided. The result of the program is a maze that is connected and contains exactly one less open passage than the total number of cells.

### DFS Baseline Generation

The baseline generator follows a similar process to Union-Find generator. However, it does not use a disjoint-set data structure, it uses DFS to determine whether two cells are already connected. For each candidate wall, DFS will start at a cell and search through the current open passages to determine if it can reach the other cell.

If the second cell cant be reached, remove the wall. Otherwise, the wall stays. This approach produces a connected maze with no cycles, but it requires searching through the maze repeatedly, leading to less efficiency, especially as the maze grows larger.


## 4. Complexity Analysis

*n* represents the total number of cells in a maze. For the square mazes generated, with side length L, *n* = L * L.

### Time Complexity

#### Union-Find Generation

Union-Find generator processes approximately 2*n* candidate walls. Each wall requires connectivity checks and a possible union operation.

Path compression and union by size have an amortized time complexity of Θ(a(*n*)) each.The function a(*n*) is the inverse Ackermann function, a very slowly growing function.

Therefore, the overall time complexity:
**Θ(*n*a(*n*))**

The inverse Ackermann function grows so slowly that the time complexity is very close to linear in practice.

#### DFS Baseline Generation

DFS processes Θ(*n*) candidate walls. Each wall may need to search through Θ(*n*) cells to determine if two cells are connected.

Therefore, worst-case time complexity would be:
**Θ(*n^2^*)**



### Space Complexity

#### Union-Find Generation

Every cell in Union-Find stores parent and size information. The entire maze and candidate wall list require space proportional to the number of cells, *n*.

Overall space complexity:
**Θ(*n*)**

#### DFS Baseline Generation

Similarly, for DFS generation, it stores the maze, candidate walls, and a visited array for connectivity searches. These require space that is proportional to the number of cells, *n*.

Overall space complexity:
**Θ(*n*)**

## 5. Evaluation

### How We Measured Run Times

We compared Union-Find and DFS in maze generation using the following maze sizes

- 10 x 10
- 25 x 25
- 50 x 50
- 100 x 100

Each maze size was tested three times. We used C++'s `std::chrono` library to measure the time required for each generator at each size for each maze. Both generators used the same random seed, to ensure they had the same exact problem to solve. 

We calculated the average runtime for each algorithm at every maze size. The benchmark measures maze generation and does not include maze display or maze solving.

### Benchmark Results

| Maze Size | Number of Cells | Union-Find Average (ms) | DFS average (ms) |
| -------- | -------- | -------- | -------- |
| 10 x 10    | 100     | 0.0443    | 0.2517 |
| 25 x 25    | 625     | 0.2081    | 11.1016 |
| 50 x 50    | 2,500     | 1.2946    | 151.8140 |
| 100 x 100    | 10,000     | 3.0411    | 2,608.2700 |

### Performance Comparison

The benchmark results show how much better the performance of Union-Find is than DFS is generating mazes. As you can tell if the maze sizing got bigger than what was tested Union-Find would continue to perform even better than DFS. This is because Union-Find is very efficient in its operations with union and connectivity checks. Meanwhile, DFS repeaedly searches through the existing maze to check if cells are connected.

## 6. AI Usage

We used ChatGPT as a tool throughout the development of this project. AI helped us to understand the Union-Find data structure, understand any code we were implementing, and troubleshoot any issues in C++.

Any issues that we had with AI in this project were usually based on our prompting to the AI, and the AI misinterpreting our prompts. These issues were easily fixable, and we knew that any AI code was working through testing the code through test files.

AI was also used to create a graph for the slideshow of our project; this was generated using Gemini.

## 7. Team Contribution

### GitHub Collaboration
 
We used GitHub to collaborate on this project; it helped keep our code organized and let us know who to contribute next and what to contribute based on our plan. We both shared our work, code, and changes through pushes and commits to the repository.

### Contributions

#### Jayden Bodson

- Implemented Union-Find data structure
- Create Union-Find maze generator
- Implemented main program demo
- Developed the benchmark program
- Worked on testing and project documentation


#### Chris Batista

- Developed the maze implementation
- Created and implemented DFS maze solver
- Implemented DFS baseline maze generator
- Ran and collected data for Benchmark data
- Worked on testing and project documentation

We both worked hard on this project, we developed great team-project skills and enhanced our understanding of C++, advanced data structures Union-Find and Depth-First Search, GitHub, presentation skills, and much more.




