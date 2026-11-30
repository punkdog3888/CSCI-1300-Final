//
// Created by William Wright on 10/28/26.
// Modified by Andy Carle for the final project.
//

// You may add, remove, or change these methods as long as you can explain why.

#include "Location.h"
#include "World.h"
#include <fstream>

World::World(){
    width = 0;
    height = 0;
}

World::World(ifstream& file) {
    file >> width >> height;      // read the two numbers from the first line

    string line;
    getline(file, line);          // consume the rest of that first line

    for (int row = 0; row < height; row++) {
        getline(file, line);
        if (!line.empty() && line.back() == '\r') line.pop_back();   // Windows line endings
        worldVector.push_back(vector<char>(line.begin(), line.end()));
    }
}


bool World::isOutOfBounds(Location& location) {
    return !location.isWithinBounds(width, height);
}

bool World::isLocationAChargingStation(Location &location) {
    return false; // TODO
}

char World::getGridSquare(int x, int y) {
    return worldVector[y][x];
}