//
// Created by William Wright on 10/28/26.
//

#ifndef CSCI1300_CS1_MISSION_H
#define CSCI1300_CS1_MISSION_H

#include <string>
#include "Location.h"
using namespace std;


class Mission {
    Location goal;
    string commands;

public:
    Mission(string theCommands);
    void setMission(string theCommands);
    bool isQuit();
    string getStatus();
    string getCommands();
    Location& getGoal();
    void setGoal(Location& newGoal);
    void setGoalReached(bool successOrFailure);
    void addSComm();
    void addRComm();

    int sComms = 0;
    int rComms = 0;

    bool goalReached = false;
};

#endif //CSCI1300_CS1_MISSION_H
