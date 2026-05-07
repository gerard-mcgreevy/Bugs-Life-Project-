#include <iostream>
#include "Board.h"

using namespace std;

void showMenu() {
    cout << "\n========== Bug Board Menu ==========" << endl;
    cout << "1. Initialise Bug Board (load from file)" << endl;
    cout << "2. Display All Bugs"                       << endl;
    cout << "3. Find a Bug"                             << endl;
    cout << "4. Tap the Bug Board (move all bugs)"      << endl;
    cout << "5. Display Life History of all Bugs"       << endl;
    cout << "6. Display All Cells"                      << endl;
    cout << "7. Run Simulation"                         << endl;
    cout << "8. Exit (write history to file)"           << endl;
    cout << "====================================" << endl;
    cout << "Enter choice: ";
}

int main() {
    int choice = 0;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                board.initialiseBugBoard("bugs.txt");
                break;

            case 2:
                board.displayAllBugs();
                break;

            case 3: {
                int id;
                cout << "Enter bug ID to find: ";
                cin >> id;
                board.findBug(id);
                break;
            }

            case 4:
                board.tapBoard();
                break;

            case 5:
                board.displayLifeHistory();
                break;

            case 6:
                board.displayAllCells();
                break;

            case 7:
                board.runSimulation();
                break;

            case 8:
                board.writeLifeHistoryToFile();
                cout << "Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice. Please enter 1-8." << endl;
                break;
        }

    } while (choice != 8);

    return 0;   
}
