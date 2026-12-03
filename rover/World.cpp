//
// Created by William Wright on 10/28/26.
// Modified by Andy Carle for the final project.
//

// You may add, remove, or change these methods as long as you can explain why.

#include "Location.h"
#include "World.h"
#include <fstream>
#include <string>
#include <iostream>

World::World(){
    width = 0;
    height = 0;
}

World::World(ifstream& file) {
    file >> width >> height;

    string line;
    getline(file, line);

    for (int row = 0; row < height; row++) {
        getline(file, line);
        if (!line.empty() && line.back() == '\r'){
            line.pop_back();
        }
        worldVector.push_back(vector<char>(line.begin(), line.end()));
    }
}

bool World::isSand(Location location){
    if (isOutOfBounds(location)){
        return false;
    }
    return worldVector[location.getY()][location.getX()] == '~';
}

void World::takeSample(Location location){
    if (!isOutOfBounds(location)){
        worldVector[location.getY()][location.getX()] = '.';
    }
}

bool World::isOutOfBounds(Location& location) {
    return !location.isWithinBounds(width, height);
}

bool World::isLocationAChargingStation(Location &location) {
    if(worldVector[location.getY()][location.getX()] == 'C'){
        return true;
    }
    return false; // TODO
}

Location World::getFirstCharge(){
    for (int row = 0; row < height; row++){
        for (int column = 0; column < width; column++){
            if (worldVector[row][column] == 'C') {
                return Location(column, row);
            }
        }
    }
    return Location(-1,-1);
}

bool World::isSample(Location location){
    if (isOutOfBounds(location)){
        return false;
    }
    if (worldVector[location.getY()][location.getX()] == '*'){
        return true;
    } else {
        return false;
    }
}

char World::getGridSquare(int x, int y) {
    return worldVector[y][x];
}

bool World::validateFile(ifstream& file){

    if (!file.is_open()) {
        cerr << "Error: file not opened" << endl;
        return false;
    }

    file >> width >> height;
    

    if (width < 1 || width > 20) {
        cerr << "Error: the width must be a whole number from 1 to 20." << endl;
        return false;
    }
    if (height < 1 || height > 20) {
        cerr << "Error: the height must be a whole number from 1 to 20." << endl;
        return false;
    }

    string line;
    getline(file, line);
    bool foundCharger = false;

    int rowCount = 0;

    while (getline(file, line)) {
        rowCount++;
        int lineNumber = rowCount+1;

        if (rowCount > height){
            cerr << "Error: more rows than height." << endl;
            return false;
        }

        if (line.length() != width){
            cerr << "Error: incorrect width" << endl;
            return false;
        }

        for (int column = 0; column < width; column++) {
            char c = line[column];
            bool valid = false;
            if (c=='.' || c == '#' || c == '~' || c == '*' || c == 'C'){
                valid = true;
            }

            if (!valid){
                cerr << "Error: invalid terrain character." << endl;
                return false;
            }

            if (c == 'C'){
                foundCharger = true;
            }
        }
    }

    if (!foundCharger){
        cerr << "Error: no charging station found." << endl;
        return false;
    }

    if (rowCount != height){
        cerr << "Error: rowCount is not equal to given height." << endl;
        return false;
    }
    
    return true;

}

bool World::isRock(Location location){
    if (worldVector[location.getY()][location.getX()] == '#'){
        return true;
    }
    return false;
}