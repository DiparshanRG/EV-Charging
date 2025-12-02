#include <iostream>
#include <fstream>
#include <string>
#include <list>
#include <queue>
#include <map>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

#include "Location.h"
#include "WeightedGraph.h"
#include "EVCharging.h"

int main() {
    EVCharging charging;

    int choice;

    while (true) {
        cout << "\nChoose a task to run:\n";
        cout << "1. Print location information\n";
        cout << "2. Print adjacency matrix\n";
        cout << "3. Task 3  List all charging stations in ascending order of charging price\n";
        cout << "4. Task 4  List adjacent charging stations\n";
        cout << "5. Task 5  Find the nearest charging station (excluding the current location)\n";
        cout << "6. Task 6  Find the cheapest charging station other than the current location\n";
        cout << "7. Task 7  Find the cheapest charging station between origin and destination\n";
        cout << "8. Task 8  Generate charging demands and calculate their charging locations\n";
        cout << "9. Task 9  Find the best location to build a new charging station\n";
        cout << "10. Task 10 Edit the graph (insert/delete vertex/edge)\n";
        cout << "0. Quit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                charging.printLocations();
                break;
            case 2:
                charging.printAdjacencyMatrix();
                break;
            case 3:
                charging.sortChargingStationsByPrice();
                break;
            case 4:
                charging.listAdjacentChargingStations();
                break;
            case 5:
                charging.findNearestChargingStation();
                break;
            case 6:
                charging.findCheapestTotalCostChargingStation();
                break;
            case 7:
                charging.findMinimumCostPathWithCharging();
                break;
            case 8: {
                charging.generateAndSaveChargingDemandsToFile("charging_results.txt");
                break;
            }
            case 9:
                charging.recommendNewChargingStation();
                break;
            case 10: {
                int choice;
                cout << "\nTask 10 - Graph Editing\n";
                cout << "1. Add new location\n";
                cout << "2. Delete location\n";
                cout << "3. Add edge\n";
                cout << "4. Delete edge\n";
                cout << "Enter your choice: ";
                cin >> choice;

                if (choice == 1) {
                    string name;
                    cout << "Enter new location name: ";
                    cin.ignore();
                    getline(cin, name);
                    charging.addLocation(name);
                } else if (choice == 2) {
                    string name;
                    cout << "Enter location name to delete: ";
                    cin.ignore();
                    getline(cin, name);
                    charging.removeLocation(name);
                }
                break;
            }

            case 0:
                cout << "Exiting program.\n";
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
