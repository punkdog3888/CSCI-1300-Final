//
// Rover Expedition: starter main program.
//
// Build and run from the Graphics1300 folder with:
//     build.bat rover          (Windows)
//     bash build.sh rover      (Mac or Linux)
// The program runs from inside the rover folder, so it finds world.txt and
// missions.txt there.
//

#include <iostream>
#include <fstream>
#include <string>
using namespace std;



#include "graphics/Color.h"
#include "graphics/Window.h"

#include "Location.h"
#include "World.h"
#include "Direction.h"
#include "Mission.h"
#include "Rover.h"
#include "WorldView.h"

int main() {
    const int WINDOW_WIDTH = 900;
    const int WINDOW_HEIGHT = 600;
    const double TIMER_SET = 0.3;
    int photocount = 0;
    string missionLine;
    Mission mission("");
    bool completed = false;
    int missionLength = missionLine.length();
    bool goalSet = false;
    bool autoRun = false;
    double autoTimer = 0;
    Location goal;

    ofstream clearing("mission_summary.csv");
    clearing << "mission,commands,goal_x,goal_y,successful,rejected,goal_reached,reset,samples,battery" << endl;
    clearing.close();

    int totalMissions = 0;
    ifstream count("missions.txt");
    string countline;
    while (getline(count,countline)){
        if(countline != "" && countline[0] != '#'){
            totalMissions++;
        }
    }

    // TODO: load the world from world.txt.
    ifstream worldFile("world.txt");
    World mars(worldFile);

    ifstream checkFile("world.txt");
    World checker;
    if (!checker.validateFile(checkFile)){
        return 1;
    }
    
    Location startingLocation{0, 0};
    Rover rover(mars, mars.getFirstCharge(), Direction::EAST, 40);
    rover.missionLength = missionLength;

    // TODO: load the missions from missions.txt.

    ifstream missions("missions.txt");

    if(!missions.is_open()){
        cerr << "Failed to open file." << endl;
        return 1;
    }

    Window window(WINDOW_WIDTH, WINDOW_HEIGHT, "Rover Expedition");
    WorldView view(mars, rover);
    int missionIndex = 0;
    bool missionActive = false;
    int missionNumber = 0;
    bool loadNext = true;

    while (window.isOpen()){
        view.totalMissions = totalMissions;
        if (window.wasKeyPressed(Key::Escape)) {
            window.close();
        }

        if (window.wasKeyPressed('N') && !missionActive && missionNumber > 0){
            loadNext = true;
            view.clearLine();
        }
        
        if (!completed && loadNext){
            loadNext = false;
            bool found = false;
            while (!found && getline(missions, missionLine)){
                found = (missionLine != "" && missionLine[0] != '#');
            }

            if (found) {
                missionActive = true;
                missionIndex = 0;
                missionNumber++;
                view.missionNumber = missionNumber;
                view.missionTick = 0;
                view.missionLength = missionLine.length();
                view.nextStep = missionLine[0];
                goalSet = false;
                autoRun  = false;
                view.clearGoal();
            } else {
                completed = true;
            }
        }
        if (window.wasMouseClicked()){
            if (!completed && missionIndex == 0){
                bool hit = view.getCellAt(window); 
                goal = view.getGoalCell();
                mission.setGoal(goal);
                mission.setGoalReached(rover.getLocation().equals(goal));
                if (hit){
                    goalSet = true;
                    goal = view.getGoalCell();
                }
            } 
        }

        bool runNext = false;

        if (goalSet && missionActive && window.wasKeyPressed(Key::Space)) {
            runNext = true;
        }

        if (goalSet && missionActive && window.wasKeyPressed(Key::Enter)){
            autoRun = true;
            autoTimer = TIMER_SET;
        }

        if (autoRun) {
            autoTimer += window.getDeltaTime();
            if (autoTimer >= TIMER_SET){
                autoTimer = 0;
                runNext = true;
            }
        }

        if (runNext){
            Mission single(string(1, missionLine[missionIndex]));
            rover.executeMission(single);
            if (rover.successful){
                mission.addSComm();
            } else {
                mission.addRComm();
            }
            missionIndex++;
            if (missionIndex >= (int)missionLine.length()) {
                missionActive = false;
                autoRun = false;
                Location tempL = rover.getLocation();
                cout << "Mission complete!" << endl;
                cout << "Rover ended at coordinates: (" << tempL.getX() << ", " << tempL.getY() << ") with heading " << rover.directionToString(rover.getDirection()) << " and battery " << rover.getBattery() << endl;
                cout << "Successful commands: " << mission.sComms << " Rejected commands: " << mission.rComms << " Samples collected: " << rover.getSamplesCollected() << endl;
                if (mission.goalReached && rover.reset){
                    cout << "Goal reached and rover reset." << endl;
                } else if (!mission.goalReached && rover.reset){
                    cout << "Goal not reached but rover reset." << endl;
                } else if (mission.goalReached && !rover.reset){
                    cout << "Goal reached but rover not reset." << endl;
                } else {
                    cout << "Goal not reached and rover not reset." << endl;
                }
                rover.outputToFile(missionNumber, missionLine, goal.getX(), goal.getY(), mission.sComms, mission.rComms, mission.goalReached, rover.reset, rover.getSamplesCollected(), rover.getBattery());
            }
            view.missionTick = missionIndex;
            view.missionLength = missionLine.length();
            view.nextStep = missionLine[missionIndex];
        }

        window.clear(Color::Black);
        view.draw(window, mars, missionLine);
        view.Draw_Rover(window);
        if(rover.getPhoto()){
            window.saveScreenshot("photo" + to_string(photocount) + ".png");
            photocount++;
            rover.clearPhotoAsk();
        }
        window.update();
    }
    return 0;
}
