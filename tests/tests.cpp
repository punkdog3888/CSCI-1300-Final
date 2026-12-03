//
// Rover Expedition: tests for the logic classes.
//
// These tests never open a window, so they don't use Graphics1300.
// Build and run them from the Graphics1300 folder with:
//     build_tests.bat          (Windows)
//     bash build_tests.sh      (Mac or Linux)
// The tests run from inside the tests folder, so put any test data files
// (such as invalid world files) there.
//

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

#include "../rover/Location.h"
#include "../rover/World.h"
#include "../rover/Direction.h"
#include "../rover/Mission.h"
#include "../rover/Rover.h"
#include "../rover/TextUtils.h"

int testsPassed = 0;
int testsFailed = 0;

// Prints whether one test passed and counts it.
void check(bool condition, string description) {
    if (condition) {
        cout << "PASS: " << description << endl;
        testsPassed++;
    } else {
        cout << "FAIL: " << description << endl;
        testsFailed++;
    }
}

void testLocation() {
    Location a(2, 3);
    Location b(2, 3);
    Location c(3, 2);
    check(a.equals(b), "locations with the same coordinates are equal");
    check(!a.equals(c), "locations with swapped coordinates are not equal");

    Location corner(9, 7);
    Location pastEastEdge(10, 7);
    Location pastSouthEdge(9, 8);
    check(corner.isWithinBounds(10, 8), "(9, 7) is inside a 10 x 8 grid");
    check(!pastEastEdge.isWithinBounds(10, 8), "(10, 7) is outside a 10 x 8 grid");
    check(!pastSouthEdge.isWithinBounds(10, 8), "(9, 8) is outside a 10 x 8 grid");
}

void testSplit() {
    string fields[3];
    split("FF,2,1", ',', fields, 3);
    check(fields[0] == "FF" && fields[1] == "2" && fields[2] == "1",
          "split separates three comma-separated fields");
}

void writeFile(string fileName, string input){
    ofstream file(fileName);
    file << input;
}

void run(Rover& rover, string commands) {
    Mission mission(commands);
    rover.executeMission(mission);
}

bool isValid(string filename){
    ifstream file(filename);
    World world;
    return world.validateFile(file);
}

void testMoves(){
    ifstream worldFile("test_world.txt");
    World world(worldFile);
    Rover rover1(world, Location(0, 0), Direction::EAST, 40);

    run(rover1, "F");
    Location here = rover1.getLocation();
    check(here.getX() == 1 && here.getY() == 0 && rover1.getBattery() == 36, "moving into sand costs 4");

    Rover rover2(world, Location(0,0), Direction::EAST, 40);
    run(rover2, "FFF");
    here = rover2.getLocation();
    check(here.getX() == 2 && here.getY() == 0 && rover2.getBattery() == 34, "Moving into a rock is rejected, costs nothing");

    Rover rover3(world, Location(0,0), Direction::EAST, 40);
    run(rover3, "LF");
    here = rover3.getLocation();
    check(here.getX() == 0 && here.getY() == 0 && rover3.getBattery() == 39, "moving out of bounds not allowed");
}

void testScanAndDrill() {
    ifstream worldFile("test_world.txt");
    World world(worldFile);
    Rover rover1(world, Location(0,0), Direction::EAST, 40);
    run(rover1, "S");
    check(rover1.getFoundSites().size() == 1 && rover1.getBattery() == 37, "scan in corner staus inside grid, finds site");

    Rover rover2(world, Location(0,0), Direction::EAST, 40);
    run(rover2, "RFLFD"); //go to unscanned site
    check(rover2.getSamplesCollected() == 0 && rover2.getBattery() == 34, "drilling into hidden site rejected");

    Rover rover3(world, Location(0,0), Direction::EAST, 40);
    run(rover3, "RFLF");
    run(rover3, "S");
    run(rover3, "D");

    check(rover3.getSamplesCollected() == 1 && rover3.getBattery() == 26, "drilling a known site allowed");

    check(!world.isSample(Location(1,1)), "a drilled site becomes open ground");

}

void testBatteryAndUnknown() {
    ifstream worldFile("test_world.txt");
    World world(worldFile);
    Rover rover1(world, Location(0,0), Direction::EAST, 1);
    run(rover1, "F");
    Location here = rover1.getLocation();
    check(here.getX() == 0 && here.getY() == 0 && rover1.getBattery() == 1 && rover1.getDirection() == Direction::EAST, "insufficient battery rejects, does nothing.");

    Rover rover2(world, Location(0,0), Direction::EAST, 40);
    run(rover2, "FXF");
    here = rover2.getLocation();
    check(here.getX() == 2 && here.getY() == 0 && rover2.getBattery() == 34, "unknown command is skipped");

}

void testCharging() {
    ifstream worldFile("test_world.text");
    World world(worldFile);
    Rover rover1(world, Location(0,0), Direction::EAST, 40);
    run(rover1, "RFFLFFFFF");
    bool arrived = false;
    Location here = rover1.getLocation();

    if (here.getX() == 5 && here.getY() == 2 && rover1.getBattery() == 24){
        arrived = true;
    }
    run(rover1, "C");
    check(arrived && rover1.getBattery() == 40, "charging at a station other than beginning");
}

void testWorlds() {
    ifstream testLoad("test_world.txt");
    World world;
    check(world.validateFile(testLoad), "a valid world file loads");

    check(!isValid("bad_size.txt"), "a width over 20 is rejected");
    check(!isValid("short_row.txt"), "a row shorter than the width is rejected");
    check(!isValid("bad_char.txt"), "a bad terrain character is rejected");
    check(!isValid("no_charger.txt"), "a map with no charging station is rejected");
    check(!isValid("missing_rows.txt"), "fewer rows than the height is rejected");
}



int main() {
    testSplit();
    testBatteryAndUnknown();
    testCharging();
    testLocation();
    testMoves();
    testScanAndDrill();
    testWorlds();
    

    // TODO: add your tests here. The project description lists the
    // tests you must include.

    cout << endl << testsPassed << " passed, " << testsFailed << " failed." << endl;
    return 0;
}
