#ifndef BUG_H
#define BUG_H

#include <iostream>
#include <list>
#include <utility>  //for pair

using namespace std;

//Direction enum 
enum class Direction {
    North = 1,
    East  = 2,
    South = 3,
    West  = 4
};

//Helper function to convert Direction to a readable string
string directionToString(Direction d);

//Bug  (Abstract Base Class)

class Bug {
protected:
    int id;                       //unique bug ID
    pair<int, int> position;      //(x, y) on the 10x10 grid
    Direction direction;          //which way the bug is facing
    int health;                   //1–20, determines fight winner
    bool alive;                   //true = alive, false = dead/eaten
    list<pair<int, int>> path;    //history of positions visited

public:
    //Constructor
    Bug(int id, pair<int,int> position, Direction direction, int health);

    //Virtual destructor
    virtual ~Bug() {}

    virtual void move() = 0;

    bool isWayBlocked();

    //Getters 
    int  getId()        const;
    pair<int,int> getPosition() const;
    Direction getDirection()    const;
    int  getHealth()    const;
    bool isAlive()      const;
    list<pair<int,int>> getPath() const;

    //Setters
    void setAlive(bool status);
    void setHealth(int h);

    //Display
    virtual void displayBug() const = 0;
};

#endif //BUG_H
