//
// Created by William Wright on 10/28/26.
// Modified by Andy Carle for the final project.
//

#ifndef CSCI1300_CS1_WORLD_H
#define CSCI1300_CS1_WORLD_H

#include "Location.h"
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// You may add, remove, or change these methods as long as you can explain why.

class World {
    int width;
    int height;
    vector<vector<char>> worldVector;

public:
    // TODO: Use an appropriate constructor to initialize from the world.txt file.
    World();
    World(ifstream& file);

    bool isOutOfBounds(Location& location);
    bool isLocationAChargingStation(Location &location);
    int getWidth() { return width;}
    int getHeight() { return height;}
    char getGridSquare(int x, int y);
    Location getFirstCharge();
    bool isSample(Location location);
    bool validateFile(ifstream& file);
    bool isSand(Location location);
    bool isRock(Location location);
    void takeSample(Location location);

};

#endif //CSCI1300_CS1_WORLD_H
