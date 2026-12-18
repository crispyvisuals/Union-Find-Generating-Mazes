
#include "../Source/MazeGenerator.h"
#include "../Source/DFSBaseline.h"

#include <iostream>
#include <chrono>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;
using namespace chrono;

// Counts passages after generation.
// This is outside the timed section.
int countPassages(const Maze& maze, int rows, int cols) {

    int total = 0;

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {

            if (col + 1 < cols &&
                !maze.hasWall(row, col, 'R')) {
                total++;
            }

            if (row + 1 < rows &&
                !maze.hasWall(row, col, 'B')) {
                total++;
            }
        }
    }

    return total;
}

int main() {

    vector<int> sizes = {10, 25, 50, 100};

    ofstream output("benchmark_results.csv", ios::app);

    output << "Size,Cells,UnionFind_ms,DFS_ms\n";

    cout << fixed << setprecision(4);

    for (int size : sizes) {

        int trials = 3;



        double ufTotal = 0;
        double dfsTotal = 0;

        cout << "\nTesting " << size << "x" << size
             << " maze..." << endl;

        MazeGenerator ufGenerator(size, size);
        DFSBaseline dfsGenerator(size, size);

        for (int trial = 0; trial < trials; trial++) {

            // Both algorithms receive the same seed.
            unsigned int seed = 42 + trial;

            // Benchmark Union-Find
            auto ufStart = steady_clock::now();

            Maze ufMaze = ufGenerator.generate(seed);

            auto ufEnd = steady_clock::now();

            double ufTime =
                duration<double, milli>(ufEnd - ufStart).count();

            ufTotal += ufTime;

            // Benchmark DFS baseline
            auto dfsStart = steady_clock::now();

            Maze dfsMaze = dfsGenerator.generate(seed);

            auto dfsEnd = steady_clock::now();

            double dfsTime =
                duration<double, milli>(dfsEnd - dfsStart).count();

            dfsTotal += dfsTime;

            // Check passage counts outside the timed sections.
            int ufPassages = countPassages(ufMaze, size, size);
            int dfsPassages = countPassages(dfsMaze, size, size);

            if (ufPassages != size * size - 1 ||
                dfsPassages != size * size - 1) {

                cout << "ERROR: Invalid maze generated!" << endl;
                return 1;
            }

            cout << "Trial " << trial + 1
                 << " | UF: " << ufTime << " ms"
                 << " | DFS: " << dfsTime << " ms"
                 << endl;
        }

        double ufAverage = ufTotal / trials;
        double dfsAverage = dfsTotal / trials;

        cout << "Average Union-Find: "
             << ufAverage << " ms" << endl;

        cout << "Average DFS: "
             << dfsAverage << " ms" << endl;

        output << size << ","
               << size * size << ","
               << ufAverage << ","
               << dfsAverage << "\n";
    }

    output.close();

    cout << "\nBenchmark complete!" << endl;
    cout << "Results saved to benchmark_results.csv" << endl;

    return 0;
}
