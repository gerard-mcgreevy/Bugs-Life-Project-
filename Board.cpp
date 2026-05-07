#include "Board.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>   //rand()
#include <ctime>     //time() for file name timestamp
#include <chrono>    //for run simulation timing
#include <thread>    //for sleep_for

using namespace std;

//Constructor / Destructor

Board::Board() {
    //Seed random number generator once here
    srand(static_cast<unsigned int>(time(0)));
}

Board::~Board() {
    //We allocated bugs on the heap with 'new', so we must delete them here
    for (Bug* bug : bug_vector) {
        delete bug;
    }
    bug_vector.clear();
}

//Private Helpers

//Searches bug_vector by ID – returns pointer for internal use only
Bug* Board::findBugById(int id) {
    for (Bug* bug : bug_vector) {
        if (bug->getId() == id) {
            return bug;
        }
    }
    return nullptr;  //not found
}

//Clears the cells grid and rebuilds it from current bug positions
void Board::updateCells() {
    //Clear every cell first
    for (int x = 0; x < 10; x++)
        for (int y = 0; y < 10; y++)
            cells[x][y].clear();

    //Place each alive bug into the correct cell
    for (Bug* bug : bug_vector) {
        if (bug->isAlive()) {
            int x = bug->getPosition().first;
            int y = bug->getPosition().second;
            cells[x][y].push_back(bug->getId());
        }
    }
}

//Fight logic
//After bugs move, if two or more alive bugs share a cell the one with
//the highest health eats the others.  Ties are broken randomly.
//The winner gains the eaten bugs' health.
void Board::fightBugs() {
    updateCells();   //rebuild the grid first

    for (int x = 0; x < 10; x++) {
        for (int y = 0; y < 10; y++) {
            if (cells[x][y].size() < 2) continue;   //no fight needed

            //Collect pointers to the alive bugs on this cell
            vector<Bug*> fighters;
            for (int bugId : cells[x][y]) {
                Bug* b = findBugById(bugId);
                if (b && b->isAlive()) fighters.push_back(b);
            }
            if (fighters.size() < 2) continue;

            //Find the highest health value
            int maxHealth = 0;
            for (Bug* b : fighters) {
                if (b->getHealth() > maxHealth)
                    maxHealth = b->getHealth();
            }

            //Gather all bugs tied for highest health
            vector<Bug*> candidates;
            for (Bug* b : fighters) {
                if (b->getHealth() == maxHealth)
                    candidates.push_back(b);
            }

            //Pick the winner (random if tied)
            Bug* winner = candidates[rand() % candidates.size()];

            //Winner eats every other bug on this cell
            int healthGained = 0;
            for (Bug* b : fighters) {
                if (b != winner) {
                    healthGained += b->getHealth();
                    b->setAlive(false);
                    cout << "  Bug " << b->getId()
                         << " was eaten by Bug " << winner->getId()
                         << " at (" << x << "," << y << ")" << endl;
                }
            }
            winner->setHealth(winner->getHealth() + healthGained);
        }
    }
}

//Returns true when only 1 (or 0) bug is still alive
bool Board::isGameOver() const {
    int aliveCount = 0;
    for (Bug* bug : bug_vector) {
        if (bug->isAlive()) aliveCount++;
    }
    return aliveCount <= 1;
}

//Menu Option 1: Initialise
//Reads bugs.txt line by line, parses each field, and creates the right bug type.
void Board::initialiseBugBoard(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "ERROR: Could not open file: " << filename << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;   //skip blank lines

        //Use a stringstream to split on ';'
        stringstream ss(line);
        string token;

        char   type;
        int    id, x, y, dirInt, health;

        //Read each field separated by ';'
        getline(ss, token, ';');  type   = token[0];
        getline(ss, token, ';');  id     = stoi(token);
        getline(ss, token, ';');  x      = stoi(token);
        getline(ss, token, ';');  y      = stoi(token);
        getline(ss, token, ';');  dirInt = stoi(token);
        getline(ss, token, ';');  health = stoi(token);

        Direction dir = static_cast<Direction>(dirInt);
        pair<int,int> pos = {x, y};

        if (type == 'C') {
            //Crawler – no hopLength field
            bug_vector.push_back(new Crawler(id, pos, dir, health));
        }
        else if (type == 'H') {
            //Hopper – one extra field: hopLength
            int hopLength;
            getline(ss, token, ';');
            hopLength = stoi(token);
            bug_vector.push_back(new Hopper(id, pos, dir, health, hopLength));
        }
    }

    file.close();
    cout << "Bug board initialised. " << bug_vector.size() << " bugs loaded." << endl;
}

//Menu Option 2: Display All Bugs
void Board::displayAllBugs() const {
    if (bug_vector.empty()) {
        cout << "No bugs loaded. Please initialise the board first." << endl;
        return;
    }
    for (Bug* bug : bug_vector) {
        bug->displayBug();   //calls the correct displayBug() via polymorphism
    }
}

//Menu Option 3: Find a Bug
void Board::findBug(int id) const {
    //We can't use the private findBugById() here (it's non-const),
    //so we do a simple search manually
    for (Bug* bug : bug_vector) {
        if (bug->getId() == id) {
            bug->displayBug();
            return;
        }
    }
    cout << "Bug " << id << " not found." << endl;
}

//Menu Option 4: Tap the Board
//Moves all alive bugs. One random bug is frozen (skipped) each tap.
void Board::tapBoard() {
    if (bug_vector.empty()) {
        cout << "No bugs loaded." << endl;
        return;
    }

    //Pick a random index to freeze
    int frozenIndex = rand() % bug_vector.size();
    cout << "Bug " << bug_vector[frozenIndex]->getId() << " is frozen this tap." << endl;

    for (int i = 0; i < (int)bug_vector.size(); i++) {
        if (i == frozenIndex) continue;          //skip the frozen bug
        if (!bug_vector[i]->isAlive()) continue; //skip dead bugs

        bug_vector[i]->move();  //calls Crawler::move() or Hopper::move() automatically
    }

    //After moving, resolve any fights on shared cells
    fightBugs();   //also updates the cells grid internally

    cout << "Board tapped. All bugs moved." << endl;
}

//Menu Option 5: Display Life History
void Board::displayLifeHistory() const {
    if (bug_vector.empty()) {
        cout << "No bugs loaded." << endl;
        return;
    }

    for (Bug* bug : bug_vector) {
        //Print id and status
        cout << bug->getId() << " ";

        //Print the path
        cout << "Path: ";
        list<pair<int,int>> path = bug->getPath();
        for (auto it = path.begin(); it != path.end(); ++it) {
            cout << "(" << it->first << "," << it->second << ")";
            if (next(it) != path.end()) cout << ",";
        }

        if (bug->isAlive())
            cout << " Alive!" << endl;
        else
            cout << " Dead." << endl;
    }
}

//Menu Option 6: Display All Cells
void Board::displayAllCells() const {
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 10; x++) {
            cout << "(" << x << "," << y << "): ";

            if (cells[x][y].empty()) {
                cout << "empty";
            } else {
                //Print every bug ID occupying this cell
                for (int i = 0; i < (int)cells[x][y].size(); i++) {
                    int bugId = cells[x][y][i];
                    //Find the bug to get its type name
                    for (Bug* b : bug_vector) {
                        if (b->getId() == bugId) {
                            //A quick way to tell the type: try dynamic_cast
                            if (dynamic_cast<Crawler*>(b))
                                cout << "Crawler " << bugId;
                            else if (dynamic_cast<Hopper*>(b))
                                cout << "Hopper " << bugId;
                        }
                    }
                    if (i < (int)cells[x][y].size() - 1) cout << ", ";
                }
            }
            cout << endl;
        }
    }
}

//Menu Option 7: Run Simulation
//Taps the board every second until only 1 bug is left.
void Board::runSimulation() {
    cout << "Starting simulation..." << endl;

    while (!isGameOver()) {
        tapBoard();
        displayAllBugs();
        this_thread::sleep_for(chrono::seconds(1));  //wait 1 second
    }

    cout << "Simulation over! Last bug standing:" << endl;
    displayAllBugs();
    writeLifeHistoryToFile();
}

//Menu Option 8: Write Life History to File
void Board::writeLifeHistoryToFile() const {
    //Build a timestamped filename like: bugs_life_history_20260428_1059.out
    time_t now = time(0);
    tm* ltm = localtime(&now);

    char filename[64];
    strftime(filename, sizeof(filename), "bugs_life_history_%Y%m%d_%H%M.out", ltm);

    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cout << "ERROR: Could not create output file." << endl;
        return;
    }

    for (Bug* bug : bug_vector) {
        outFile << bug->getId() << " Path: ";

        list<pair<int,int>> path = bug->getPath();
        for (auto it = path.begin(); it != path.end(); ++it) {
            outFile << "(" << it->first << "," << it->second << ")";
            if (next(it) != path.end()) outFile << ",";
        }

        outFile << (bug->isAlive() ? " Alive!" : " Dead.") << "\n";
    }

    outFile.close();
    cout << "Life history written to: " << filename << endl;
}
