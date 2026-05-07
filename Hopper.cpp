#include "Hopper.h"
#include <cstdlib>   //for rand()
#include <iostream>
#include <algorithm> //for min()

using namespace std;

//Constructor 
Hopper::Hopper(int id, pair<int,int> position, Direction direction, int health, int hopLength)
    : Bug(id, position, direction, health), hopLength(hopLength)
{
    
}

//move()
//Hopper movement rules:
//1. If the way is COMPLETELY blocked (at edge, facing it), pick a random direction.
//Keep picking until it can move at least 1 step.
//2. Try to hop 'hopLength' units. If the full hop would go off the board,
//move to the edge cell instead (it "hits the wall").
//3. Record the new position in the path history.
void Hopper::move() {
    //pick a new direction if stuck
    while (isWayBlocked()) {
        int randomDir = (rand() % 4) + 1;
        direction = static_cast<Direction>(randomDir);
    }

    //work out the new position, clamping to board edges (0–9)
    if (direction == Direction::North) {
 
        position.second = max(0, position.second - hopLength);
    }
    else if (direction == Direction::South) {
        
        position.second = min(9, position.second + hopLength);
    }
    else if (direction == Direction::East) {
      
        position.first = min(9, position.first + hopLength);
    }
    else if (direction == Direction::West) {
       
        position.first = max(0, position.first - hopLength);
    }

    //Step 3 – record new position
    path.push_back(position);
}

//Getter
int Hopper::getHopLength() const { return hopLength; }

//displayBug()
void Hopper::displayBug() const {
    cout << id
         << " Hopper"
         << " (" << position.first << "," << position.second << ")"
         << " Health: " << health
         << " Direction: " << directionToString(direction)
         << " HopLength: " << hopLength
         << " Status: " << (alive ? "Alive" : "Dead")
         << endl;
}
