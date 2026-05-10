#ifndef CRAWLER_H
#define CRAWLER_H

#include "Bug.h"

//Crawler  (Derived from Bug)
//Moves 1 cell at a time in the direction it faces.
class Crawler : public Bug {
public:
    //Constructor – passes everything up to the Bug constructor
    Crawler(int id, pair<int,int> position, Direction direction, int health);

    //Override move() with Crawler-specific rules
    void move() override;

    //Override display to print Crawler details
    void displayBug() const override;
};

#endif //CRAWLER_H
