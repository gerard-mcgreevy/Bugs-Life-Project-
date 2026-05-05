#include "Bug.h"
#include <iostream>

using namespace std;

//Helper
string directionToString(Direction d) {
    switch (d) {
        case Direction::North: return "North";
        case Direction::East:  return "East";
        case Direction::South: return "South";
        case Direction::West:  return "West";
        default:               return "Unknown";
    }
}

//Constructor
Bug::Bug(int id, pair<int,int> position, Direction direction, int health)
    : id(id), position(position), direction(direction), health(health), alive(true)
{
    //Record the starting position in the path straight away
    path.push_back(position);
}

//isWayBlocked
//Returns true if the bug is pressed against an edge AND facing that edge.
//The board is 10x10, so valid x and y values are 0–9.
bool Bug::isWayBlocked() {
    if (direction == Direction::North && position.second == 0) return true;
    if (direction == Direction::South && position.second == 9) return true;
    if (direction == Direction::West  && position.first  == 0) return true;
    if (direction == Direction::East  && position.first  == 9) return true;
    return false;
}

//Getters
int  Bug::getId()      const { return id; }
pair<int,int> Bug::getPosition()  const { return position; }
Direction Bug::getDirection()     const { return direction; }
int  Bug::getHealth()  const { return health; }
bool Bug::isAlive()    const { return alive; }
list<pair<int,int>> Bug::getPath() const { return path; }

//Setters
void Bug::setAlive(bool status) { alive = status; }
void Bug::setHealth(int h)      { health = h; }
