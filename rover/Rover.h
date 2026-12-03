//
// Created by William Wright on 10/28/26.
//

#ifndef CSCI1300_CS1_ROVER_H
#define CSCI1300_CS1_ROVER_H
#include "Direction.h"
#include "Location.h"
#include "Mission.h"
#include "World.h"
#include "fstream"

class Rover {
private:
    static const char COMMAND_FORWARD = 'F';
    static const char COMMAND_BACK = 'B';
    static const char COMMAND_LEFT = 'L';
    static const char COMMAND_RIGHT = 'R';
    static const char COMMAND_SCAN = 'S';
    static const char COMMAND_CHARGE = 'C';
    static const char COMMAND_PHOTO = 'P';
    static const char COMMAND_DRILL = 'D';
    static const int SAND_MOVE_COST = 4;
    static const int SAND_BACK_COST = 5;
    static const int MOVE_COST = 2;
    static const int BACK_COST = 3;
    static const int DRILL_COST = 5;
    static const int PHOTO_COST = 1;
    static const int TURN_COST = 1;
    static const int SCAN_COST = 3;
    static const int FULL_CHARGE = 40;

    int samplesCollected = 0;
    bool photo = false;

    string lastReason;
    int sitesScanned = 0;

    Location location;
    Direction heading;
    int batteryLevel;
    World& world;

    fstream mission_summary;

    vector<Location> foundSites;

    bool isAtLocation(Location& position);
    void setPosition(Location next);
    string toResp(bool input){
        if(input){
            return "yes";
        }
        else {return "no";}
    }

    bool turnLeft();
    bool turnRight();
    bool goForward();
    bool charge();
    bool scan();
    bool goBackward();
    bool drill();
    bool photograph();

    void printCommandStatus(char command, bool wasSuccessful);

public:
    // TODO: You'll need additional member functions for this class
    Rover(World& mars, Location initialLocation, Direction initialHeading, int initialBatteryLevel);
    string directionToString(Direction direction);

    int missionLength;
    int checkStep = 0;
    bool executeCommand(char command);
    string toString();
    bool successful = false;

    void executeMission(Mission &mission);
    bool reset = false;

    Location getLocation();
    Direction getDirection();
    int getBattery();

    vector<Location> getFoundSites();

    bool getPhoto();
    void clearPhotoAsk();
    int getSamplesCollected();

    string returnDirectionStr();

    void outputToFile(int mission, string commands, int goal_x, int goal_y, int sComms, int rComms, bool goal_reached, bool reset, int samples, int battery);
};

#endif //CSCI1300_CS1_ROVER_H
