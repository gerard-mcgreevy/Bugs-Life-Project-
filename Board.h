#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <string>
#include "Bug.h"
#include "Crawler.h"
#include "Hopper.h"

using namespace std;

//Board  (Encapsulates all bugs and the grid)
////Rules:
//- Only the Board knows about the internal vector and cells.
//- Public functions return COPIES of data, never references/pointers.
class Board {
private:
    //The main storage – pointers so we can store both Crawlers and Hoppers
    vector<Bug*> bug_vector;

    //The 10x10 grid – each cell holds a list of bug IDs currently on it.
    //We use a 2D array of vectors for simplicity.
    //cells[x][y] = list of bug IDs on that cell
    vector<int> cells[10][10];

    //Private helpers
    //Find a bug by ID – returns a raw pointer for INTERNAL use only
    Bug* findBugById(int id);

    //Update the cells grid to reflect every bug's current position
    void updateCells();

    //After a tap, resolve fights on cells with multiple alive bugs
    void fightBugs();

public:
    //Constructor / Destructor
    Board();
    ~Board();   //frees all heap-allocated bugs

    //Menu option 1
    //Read bugs.txt and populate bug_vector
    void initialiseBugBoard(const string& filename);

    //Menu option 2
    //Print every bug's details
    void displayAllBugs() const;

    //Menu option 3
    //Ask user for an ID and display that bug, or "not found"
    void findBug(int id) const;

    //Menu option 4
    //Move all (alive) bugs – one random bug is frozen per tap
    void tapBoard();

    //Menu option 5
    //Print the full path history of every bug
    void displayLifeHistory() const;

    //Menu option 6
    //Print every cell and which bugs are on it
    void displayAllCells() const;

    //Menu option 7
    //Keep tapping every second until 1 bug remains
    void runSimulation();

    //Menu option 8
    //Write life history to a timestamped .out file
    void writeLifeHistoryToFile() const;

    //Helper: check if the simulation/game is over
    bool isGameOver() const;
};

#endif //BOARD_H
