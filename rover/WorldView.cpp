//
// WorldView draws the world, the rover, and the status panel.
//

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
using namespace std;

#include "graphics/Window.h"
#include "graphics/Color.h"
#include "graphics/Point.h"
#include "graphics/Triangle.h"
#include "graphics/Rectangle.h"
#include "graphics/Text.h"
#include "WorldView.h"
#include "graphics/Circle.h"

// The part after the colon is a member initializer list. It sets world and
// rover before the constructor body runs, which is the only way to set a
// reference member.
WorldView::WorldView(World& theWorld, Rover& theRover)
    : world(theWorld), rover(theRover) {
}

Location WorldView::getStartLocation(){
    return startLocation;
}   

void WorldView::draw(Window& window, World world) {
    // TODO: draw everything. Replace ALL of the code below with your own.
    char gridSquare = '.';
    int x;
    int y;
    vector<int> sSiteX;
    vector<int> sSiteY;
    int filler = window.getWidth()/100;

    if (world.getWidth() > 20 || world.getWidth() < 1 || world.getHeight() > 20 || world.getHeight() < 1) {
        return;
    }

    bool cSquare = false;
    bool firstChargerFound = false;
    if (world.getWidth() == 0 || world.getHeight() == 0) {
        return;
    }

    int totalWidth  = (window.getWidth()-filler)*0.7  / world.getWidth();
    int totalHeight = (window.getHeight()-filler)*0.7 / world.getHeight();

    int sideLength = totalWidth;

    if (world.getHeight() > world.getWidth()){
        sideLength = totalHeight;
    }

    gridSize = sideLength;

    Rectangle infoPanel(Point((window.getWidth()*0.7)+filler*2, filler), (window.getWidth()*0.3)-filler*4,(window.getHeight()-filler*2), Color(119, 98, 255));
    infoPanel.setOutlineColor(Color(37, 0, 125));
    infoPanel.draw(window);

    //drawing the panels
    for (int row = 0; row < world.getHeight(); row++){
        for (int column = 0; column < world.getWidth(); column++){
            
            gridSquare = world.getGridSquare(column, row);

            Color color = Color(193, 68, 14);               // default
            if (gridSquare == '#') { //rock
                color = Color(161, 56, 0);                  
            } else if (gridSquare == '.') { //Open ground         
                color = Color(193, 68, 14);
            } else if (gridSquare == '~') { //Sand
                color = Color(255, 134, 69);
            } else if (gridSquare == 'C') { //Charging Station
                cSquare = true;
            } else if (gridSquare == '*')  {
                sSiteX.push_back(column);
                sSiteY.push_back(row);
                color = Color(193, 68, 14);
            }
            x = filler + column + (column*sideLength);
            y = filler + row + (row*sideLength);

            Rectangle gridSquare(Point(x, y), sideLength-1, sideLength-1, color);
            gridSquare.draw(window);

            if (cSquare){
                Text cText("C", Point(x+(sideLength/2) - (filler/2), y+(sideLength/2) - (filler/2)), Color::Black, 1);
                Rectangle chargeSquare(Point((double)x+(sideLength*0.1), (double)y+(sideLength*0.1)), 
                sideLength*0.8, sideLength*0.8, Color::Yellow);

                chargeSquare.setOutlineColor(Color(227, 223, 0));

                chargeSquare.draw(window);
                cText.draw(window);
            }
            if (!firstChargerFound){
                startLocation = Location(column, row);
            }

            cSquare = false;
        }

        vector<Location> found = rover.getFoundSites();

        for (int i = 0; i < found.size(); i++){
            double centerX = filler + (sideLength+1) * found[i].getX() + (gridSize/2.0);
            double centerY = filler + (sideLength+1) * found[i].getY() + (gridSize/2.0);
            Circle sampleMark(Point(centerX,centerY), gridSize*0.5, Color::Red);
            sampleMark.draw(window);
        }
    }

    //drawing the rover
    

    Text exit("Escape: quit", Point(window.getWidth()*0.7+30, window.getHeight()*0.95), Color::LightGray, 1);
    exit.draw(window);
}

void WorldView::Draw_Rover(Window& window){
    Point center(0,0);
    int filler = window.getWidth()/100;
    double radius = gridSize/2;
    double rotator = radius*(sqrt(2)/2);

    Direction heading = rover.getDirection();
    Location location = rover.getLocation();
    center = Point(filler + (gridSize+1)*location.getX() + (radius), filler + (gridSize+1)*location.getY() + (radius));

    Point p1(0,0);
    Point p2(0,0);
    Point p3(0,0);

    switch (heading){
        case Direction::NORTH:
            p1 = Point(center.x, center.y-(radius));
            p2 = Point(center.x-(rotator), center.y+(rotator));
            p3 = Point(center.x+(rotator), center.y+(rotator));
            break;
        case Direction::EAST:
            p1 = Point(center.x+radius,center.y);
            p2 = Point(center.x-(rotator), center.y-rotator);
            p3 = Point(center.x-rotator, center.y+rotator);
            break;
        case Direction::SOUTH:
            p1 = Point(center.x, center.y+radius);
            p2 = Point(center.x+rotator,center.y-rotator);
            p3 = Point(center.x-rotator,center.y-rotator);
            break;
        case Direction::WEST:
            p1 = Point(center.x-radius, center.y);
            p2 = Point(center.x+rotator,center.y+rotator);
            p3 = Point(center.x+rotator,center.y-rotator);
            break;
    }

    Triangle roverSprite(p1, p2, p3, Color::White);
    roverSprite.draw(window);
}
