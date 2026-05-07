#ifndef HOPPER_H
#define HOPPER_H

#include "Bug.h"


//Hopper  (Derived from Bug)
//Moves 'hopLength' cells at a time. If it would go off the board
//it stops at the edge instead.

class Hopper : public Bug {
private:
    int hopLength;   /distance per hop (2–4 units)

public:
    Hopper(int id, pair<int,int> position, Direction direction, int health, int hopLength);

    void move() override;

    void displayBug() const override;

    int getHopLength() const;
};

#endif 
