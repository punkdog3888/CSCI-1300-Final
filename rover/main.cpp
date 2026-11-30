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

#include "graphics/Window.h"
#include "graphics/Color.h"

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
    char command;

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
    while (getline(missions, missionLine)){
        int i = 0;
        while (window.isOpen() && i < missionLine.length()) {
            // 1. Update: read input and change the program's state.
            if (window.wasKeyPressed(Key::Escape)) {
                window.close();
            }
            command = missionLine[i];
            // 2. Clear, 3. draw, 4. show.
            window.clear(Color::Black);
            view.draw(window, mars);
            window.update();
        }
    }

    return 0;
}
