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
    string missionLine;
    Mission mission("");
    char command;
    bool completed = false;

    // TODO: load the world from world.txt.
    ifstream worldFile("world.txt");
    if (!worldFile.is_open()){
        cerr << "world file failed to open." << endl;
        return 1;
    }
    World mars(worldFile);
    
    Location startingLocation{0, 0};
    Rover rover(mars, startingLocation, Direction::EAST, 40);

    // TODO: load the missions from missions.txt.

    ifstream missions("missions.txt");

    if(!missions.is_open()){
        cerr << "Failed to open file." << endl;
        return 1;
    }

    Window window(WINDOW_WIDTH, WINDOW_HEIGHT, "Rover Expedition");
    WorldView view(mars, rover);
    while (window.isOpen()){

        if (window.wasKeyPressed(Key::Escape)) {
            window.close();
        }

        if (!completed){
           if (getline(missions, missionLine)){
                if (missionLine != "" && missionLine[0] != '#') {
                    mission.setMission(missionLine);
                    rover.executeMission(mission);
                }
           } else {
                completed = true;
           }
        }

        window.clear(Color::Black);
        view.draw(window, mars);
        view.Draw_Rover(rover.getLocation(), rover.getDirection(), window);
        window.update();
    }
    return 0;
}
