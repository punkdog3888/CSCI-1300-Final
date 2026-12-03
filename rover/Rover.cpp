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
    if (batteryLevel < TURN_COST){
        lastReason = "insufficient battery";
        return false;
    }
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
    if (batteryLevel < TURN_COST){
        lastReason = "insufficient battery";
        return false;
    }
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
    int amountFound = 0;
    if (batteryLevel < SCAN_COST){
        lastReason = "insufficient battery";
        return false;
    }
    batteryLevel -= SCAN_COST;
    sitesScanned = 0;

    for (int dy = -1; dy <= 1; dy++){
        for (int dx = -1; dx <= 1; dx++){
            Location neighbor;
            neighbor = {location.getX() + dx, location.getY() + dy};
            

            if (world.isSample(neighbor)){
                bool alreadyFound = false;
                for (int i = 0; i < foundSites.size(); i++){
                    if (foundSites[i].equals(neighbor)){
                        alreadyFound = true;
                    }
                }
                if (!alreadyFound){
                    foundSites.push_back(neighbor);
                    amountFound++;
                }
            }
        }
    }
    sitesScanned = amountFound;
    return true;
}

bool Rover::drill(){
    bool found = false;
    for (int i = 0; i < foundSites.size(); i++){
        if (foundSites[i].equals(location)){
            if(batteryLevel >= DRILL_COST){
                foundSites.erase(foundSites.begin() + i);
                world.takeSample(location);
                samplesCollected++;
            }
            found = true;
        }
    }
    if (!found){
        lastReason = "No sample site present";
        return false;
    } else if (batteryLevel < DRILL_COST) {
        lastReason = "insufficient battery";
        return false;
    } else if (found){
        batteryLevel -= DRILL_COST;
        return true;
    }
    return false;
}

bool Rover::photograph() {
    if (batteryLevel < PHOTO_COST) {
        lastReason = "insufficient battery";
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
    lastReason = "Not a charging station";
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
        lastReason = "Out of bounds.";
        return false; // command failed, tried to move outside world boundaries
    }

    int cost = MOVE_COST;
    if (world.isSand(nextPossibleLocation)){
        cost = SAND_MOVE_COST;
    }
    if (world.isRock(nextPossibleLocation)){
        lastReason = "cannot progress, next tile is rock.";
        return false;
    }
    if (batteryLevel < cost) {
        lastReason = "insufficient battery";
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
        lastReason = "Out of Bounds";
        return false; // command failed, tried to move outside world boundaries
    }

    if (world.isRock(nextPossibleLocation)){
        lastReason = "Cannot progress, next tile is rock";
        return false;
    }

    int cost = BACK_COST;
    if (world.isSand(nextPossibleLocation)){
        cost = SAND_BACK_COST;
    }
    if (batteryLevel < cost) {
        lastReason = "insufficient battery";
        return false;
    }

    location = nextPossibleLocation;
    batteryLevel -= cost;
    return true;
}

bool Rover::executeCommand(const char command) {
    lastReason = "";
    sitesScanned = 0;
    bool wasSuccessful = false;
    switch (command) {
        case COMMAND_FORWARD: wasSuccessful = goForward(); reset = false; break;
        case COMMAND_LEFT: wasSuccessful = turnLeft(); reset = false; break;
        case COMMAND_RIGHT: wasSuccessful = turnRight(); reset = false; break;
        case COMMAND_SCAN: wasSuccessful = scan(); reset = false; break;
        case COMMAND_CHARGE: 
            wasSuccessful = charge(); 
            reset = wasSuccessful;
            break;
        case COMMAND_BACK: wasSuccessful = goBackward(); reset = false; break;
        case COMMAND_DRILL: wasSuccessful = drill(); reset = false; break;
        case COMMAND_PHOTO: wasSuccessful = photograph(); reset = false; break;
        default:
            std::cout << "Command " << command << " failed." << endl;
            lastReason = "invalid command";
            reset = false;
            break;
    }
    printCommandStatus(command, wasSuccessful);
    successful = wasSuccessful;
    return wasSuccessful;
}

void Rover::executeMission(Mission& mission) {
    bool goalReached = false;
    for (char command: mission.getCommands()) {
        bool successful = executeCommand(command);
        if (successful) {
            mission.addSComm();
        } else {
            mission.addRComm();
        }
        goalReached = goalReached || isAtLocation(mission.getGoal());
    }
    mission.setGoalReached(goalReached);
}

void Rover::printCommandStatus(char command, bool wasSuccessful) {
    std::cout << "Command " << command << " ";
    if (wasSuccessful) {
        std::cout << "succeeded. ";
        if (command == COMMAND_SCAN) {
            std::cout << "Scan found" << sitesScanned << " new sample site(s)" << endl;
        }
        if (command == COMMAND_DRILL) {
            std::cout << "Samples collected. Total samples: " << samplesCollected << endl;
        }
    } else {
        std::cout << "Command Failed: " << lastReason;
    }
    std::cout << toString() << endl;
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

void Rover::outputToFile(int mission, string commands, int goal_x, int goal_y, int sComms, int rComms, bool goal_reached, bool reset, int samples, int battery){
    mission_summary.open("mission_summary.csv", ios::out | ios::app);
    mission_summary 
         << mission << ","
         << commands << ","
         << goal_x << ","
         << goal_y << ","
         << sComms << ","
         << rComms << ","
         << toResp(goal_reached) << ","
         << toResp(reset) << ","
         << samples << ","
         << battery << "\n";
    mission_summary.close();
}