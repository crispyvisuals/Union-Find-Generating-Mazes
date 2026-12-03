#include "../Source/MazeGenerator.h"
#include <iostream>

using namespace std;

int main(){
    // creating the generator
    MazeGenerator generator(3,3);

    // generating a random maze
    Maze maze = generator.generate();

    cout << "Maze generated successfully!" << endl;

    return 0;


}