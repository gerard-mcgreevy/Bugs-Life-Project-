#include "Crawler.h"
#include <cstdlib>   //for rand()
#include <iostream>

using namespace std;

//Constructor
Crawler::Crawler(int id, pair<int,int> position, Direction direction, int health)
    : Bug(id, position, direction, health)   //call the Bug constructor
{
    
}

//move()
//Crawler movement rules:
//1. If the way is blocked (at edge, facing that edge), pick a random new direction.
//Keep picking until the way is NOT blocked.
//2. Move 1 step in the current direction.
//3. Record the new position in the path history.
void Crawler::move() {
    //pick a new direction if stuck at edge
    while (isWayBlocked()) {

        int randomDir = (rand() % 4) + 1;
        direction = static_cast<Direction>(randomDir);
    }

    //move 1 unit in the current direction
    if (direction == Direction::North) position.second -= 1;
    if (direction == Direction::South) position.second += 1;
    if (direction == Direction::East)  position.first  += 1;
    if (direction == Direction::West)  position.first  -= 1;

    //record new position
    path.push_back(position);
}

//displayBug()
void Crawler::displayBug() const {
    cout << id
         << " Crawler"
         << " (" << position.first << "," << position.second << ")"
         << " Health: " << health
         << " Direction: " << directionToString(direction)
         << " Status: " << (alive ? "Alive" : "Dead")
         << endl;
}
