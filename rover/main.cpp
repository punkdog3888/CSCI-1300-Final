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
    int photocount = 0;
    string missionLine;
    Mission mission("");
    bool completed = false;
    int missionLength = missionLine.length();
    int completedCommands = 0;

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

    while (window.isOpen()){

        if (window.wasKeyPressed(Key::Escape)) {
            window.close();
        }

        if (!completed && window.wasKeyPressed(Key::Space)){
            if (!missionActive) {
                bool found = false;
                while (!found && getline(missions, missionLine)){
                    found = (missionLine != "" && missionLine[0] != '#');
                }
                if (found) {
                    missionActive = true;
                    missionIndex = 0;
                } else {
                    completed = true;
                }
            }

            if (missionActive){
                mission.setMission(missionLine);
                Mission single(string(1, missionLine[missionIndex]));
                rover.executeMission(single);
                missionIndex++;
                if (missionIndex >= missionLine.length()) {
                    missionActive = false;
                }
                view.missionTick = missionIndex;
                view.missionLength = missionLine.length();
                view.nextStep = missionLine[missionIndex];
           } else {
                completed = true;
                missionIndex = 0;
           }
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
