//
// Created by William Wright on 10/28/26.
//
#include <iostream>

using namespace std;

#include "Location.h"
#include "Direction.h"
#include "Mission.h"
#include "World.h"
#include "Rover.h"

string Rover::directionToString(Direction direction) {
    switch (direction) {
        case Direction::NORTH: return "NORTH";
        case Direction::EAST: return "EAST";
        case Direction::SOUTH: return "SOUTH";
        case Direction::WEST: return "WEST";
    }
    return "UNKNOWN";
}

vector<Location> Rover::getFoundSites(){
    return foundSites;
}

Rover::Rover(World& mars, Location initialLocation, Direction initialHeading, int initialBatteryLevel) 
    : world(mars), batteryLevel(initialBatteryLevel){
    world = mars;
    location = initialLocation;
    heading = initialHeading;
    batteryLevel = initialBatteryLevel;
}

void Rover::setPosition(Location next) {
    location = next;
}

bool Rover::turnLeft() {
    if (batteryLevel < TURN_COST)
        return false;
    switch (heading) {
        case Direction::NORTH: heading = Direction::WEST;
            break;
        case Direction::EAST: heading = Direction::NORTH;
            break;
        case Direction::SOUTH: heading = Direction::EAST;
            break;
        case Direction::WEST: heading = Direction::SOUTH;
            break;
    }
    batteryLevel -= TURN_COST;
    return true;
}

bool Rover::turnRight() {
    if (batteryLevel < TURN_COST)
        return false;
    switch (heading) {
        case Direction::NORTH: heading = Direction::EAST;
            break;
        case Direction::EAST: heading = Direction::SOUTH;
            break;
        case Direction::SOUTH: heading = Direction::WEST;
            break;
        case Direction::WEST: heading = Direction::NORTH;
            break;
    }
    batteryLevel -= TURN_COST;
    return true;
}

bool Rover::scan() {
    if (batteryLevel < SCAN_COST)
        return false;
    batteryLevel -= SCAN_COST;

    for (int dy = -1; dy <= 1; dy++){
        for (int dx = -1; dx <= 1; dx++){
            Location neighbor;
            if (dx != 0 || dy != 0){
                neighbor = {location.getX() + dx, location.getY() + dy};
            }

            if (world.isSample(neighbor)){
                foundSites.push_back(neighbor);
                bool alreadyFound = false;
                for (int i = 0; i < foundSites.size(); i++){
                    if (foundSites[i].equals(neighbor)){
                        alreadyFound = true;
                    }
                }
                if (!alreadyFound){
                    foundSites.push_back(neighbor);
                }
            }
        }
    }
    return true;
}

bool Rover::drill(){
    if (batteryLevel < DRILL_COST) {
        return false;
    }
    for (int i = 0; i < foundSites.size(); i++){
        if (foundSites[i].equals(location)){
            foundSites.erase(foundSites.begin() + i);
            world.takeSample(location);
            samplesCollected++;
            batteryLevel -= DRILL_COST;
            return true;
        }
    }
    return false;
}

bool Rover::photograph() {
    if (batteryLevel < PHOTO_COST) {
        return false;
    }
    batteryLevel -= PHOTO_COST;
    photo = true;
    return true;
}

bool Rover::getPhoto() {return photo;}
void Rover::clearPhotoAsk() {photo = false;}
int Rover::getSamplesCollected() {return samplesCollected;}

bool Rover::isAtLocation(Location& position) {
    return location.equals(position);
}

bool Rover::charge() {
    if (world.isLocationAChargingStation(location)) {
        batteryLevel = FULL_CHARGE;
        return true;
    }
    return false;
}

int Rover::getBattery(){
    return batteryLevel;
}

string Rover::toString() {
    return "coordinates: " + location.toString()
           + ", Heading: " + directionToString(heading)
           + ", Battery: " + to_string(batteryLevel);
}



bool Rover::goForward() {
    Location nextPossibleLocation = location;
    switch (heading) {
        case Direction::NORTH: nextPossibleLocation.decY();   // y increases to the south
            break;
        case Direction::SOUTH: nextPossibleLocation.incY();
            break;
        case Direction::EAST: nextPossibleLocation.incX();
            break;
        case Direction::WEST: nextPossibleLocation.decX();
            break;
    }

    if (world.isOutOfBounds(nextPossibleLocation)) {
        return false; // command failed, tried to move outside world boundaries
    }

    int cost = MOVE_COST;
    if (world.isSand(nextPossibleLocation)){
        cost = SAND_MOVE_COST;
    }
    if (batteryLevel < cost) {
        return false;
    }

    location = nextPossibleLocation;
    batteryLevel -= cost;
    return true;
}

bool Rover::goBackward() {
    Location nextPossibleLocation = location;
    switch (heading) {
        case Direction::NORTH: nextPossibleLocation.incY();   // y increases to the south
            break;
        case Direction::SOUTH: nextPossibleLocation.decY();
            break;
        case Direction::EAST: nextPossibleLocation.decX();
            break;
        case Direction::WEST: nextPossibleLocation.incX();
            break;
    }

    if (world.isOutOfBounds(nextPossibleLocation)) {
        return false; // command failed, tried to move outside world boundaries
    }

    int cost = BACK_COST;
    if (world.isSand(nextPossibleLocation)){
        cost = SAND_BACK_COST;
    }
    if (batteryLevel < cost) {
        return false;
    }

    location = nextPossibleLocation;
    batteryLevel -= cost;
    return true;
}

bool Rover::executeCommand(const char command) {
    bool wasSuccessful = false;
    switch (command) {
        case COMMAND_FORWARD: wasSuccessful = goForward(); break;
        case COMMAND_LEFT: wasSuccessful = turnLeft(); break;
        case COMMAND_RIGHT: wasSuccessful = turnRight(); break;
        case COMMAND_SCAN: wasSuccessful = scan(); break;
        case COMMAND_CHARGE: wasSuccessful = charge(); break;
        case COMMAND_BACK: wasSuccessful = goBackward(); break;
        case COMMAND_DRILL: wasSuccessful = drill(); break;
        case COMMAND_PHOTO: wasSuccessful = photograph(); break;
        default:
            cout << "Command " << command << " failed. Invalid command."<< endl;
            return false;
    }
    printCommandStatus(command, wasSuccessful);
    return wasSuccessful;
}

void Rover::executeMission(Mission& mission) {
    bool goalReached = false;
    for (char command: mission.getCommands()) {
        bool successful = executeCommand(command);
        if (successful) {
            mission.incrementSuccessfulCommandCount();
        }
        goalReached = goalReached || isAtLocation(mission.getGoal());
    }
    mission.setGoalReached(goalReached);
}

void Rover::printCommandStatus(char command, bool wasSuccessful) {
    cout << "Command " << command << " ";
    if (wasSuccessful) {
        cout << "succeeded. ";
    } else {
        cout << "failed. ";
    }
    cout << toString() << endl;
}

Location Rover::getLocation(){
    return location;
}

Direction Rover::getDirection(){
    return heading;
}

string Rover::returnDirectionStr(){
    return directionToString(heading);
}