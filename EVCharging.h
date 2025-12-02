
#ifndef EVCHARGING_H_
#define EVCHARGING_H_
#include <algorithm>
#include <vector>

struct EVDemand {
    int originIndex;
    int destinationIndex;
    int chargeAmount;
};


class EVCharging {
private:
	map<int, Location> locations;
	int numberOfLocations;
	WeightedGraphType* weightedGraph;
    vector<EVDemand> demands;

public:
	EVCharging();
	~EVCharging();
	void inputLocations();
	void printLocations();
	void printAdjacencyMatrix();
    void sortChargingStationsByPrice();
    void listAdjacentChargingStations();
    void findNearestChargingStation();
    void findCheapestTotalCostChargingStation();
    void findMinimumCostPathWithCharging();
    void generateAndSaveChargingDemandsToFile(const string& outputFile);
    void recommendNewChargingStation();

    void addLocation(const string& name);
    void removeLocation(const string& name);



};

EVCharging::EVCharging() {
	inputLocations();
	weightedGraph = new WeightedGraphType(numberOfLocations);
}

EVCharging::~EVCharging() {
	delete weightedGraph;
}
void EVCharging::inputLocations() {
	ifstream infile;
	char fileName[50] = "Locations.txt";
	infile.open(fileName);

	if (!infile) {
		cout << "Cannot open input file." << endl;
		return;
	}

	int locationIndex = 0;

	while (!infile.eof()) {
		Location s;
		string charger;
		string price;
		while (!infile.eof()) {
			getline(infile, s.locationName, ',');
			getline(infile, charger, ',');
			getline(infile, price);
			s.chargerInstalled = (stoi(charger) == 1) ? true : false;
			s.chargingPrice = stod(price);
			s.index = locationIndex;
			locations[locationIndex] = s;
			locationIndex++;
		}
	}

	numberOfLocations = locationIndex;
}

void EVCharging::printLocations() {
	cout << "List of locations and charging information " << endl;
	cout << setw (8) << "Index" << setw (20) << "Location name" << setw (20) <<"Charging station" << setw(20) << "Charging price" << endl;

	map<int, Location>::iterator it = locations.begin();

	for (; it != locations.end(); it++) {
		it->second.printLocation();
	}

    cout << endl;
}

void EVCharging::printAdjacencyMatrix() {
	cout << "Adjacency matrix (0 means no direct connection, non-zero value represents the distance of adjacent locations)\n" << endl;
	cout << setw(13) << " ";
	for (int i = 0; i < numberOfLocations; i++) {
		cout << setw(13) << locations[i].locationName;
	}
	cout << fixed << endl;
	for (int i = 0; i < numberOfLocations; i++) {
		cout << setw(13) << locations[i].locationName;
		for (int j = 0; j < numberOfLocations; j++) {
			cout << setw(13) << fixed << (weightedGraph->getWeight(i,j) == DBL_MAX ? 0.0 : weightedGraph->getWeight(i,j));
		}
		cout << endl;
	}
}
void EVCharging::sortChargingStationsByPrice() {
    vector<Location> chargingStations;

    for (const auto& entry : locations) {
        const Location& loc = entry.second;
        if (loc.chargerInstalled) {
            chargingStations.push_back(loc);
        }
    }

    sort(chargingStations.begin(), chargingStations.end(),
         [](const Location& a, const Location& b) {
             return a.chargingPrice < b.chargingPrice;
         });

    cout << "\nCharging stations sorted by price:\n";
    cout << setw(6) << "Index" << setw(20) << "Location" << setw(20) << "Charging Price" << endl;
    for (const auto& loc : chargingStations) {
        cout << setw(6) << loc.index << setw(20) << loc.locationName;
        if (loc.chargingPrice == 0)
            cout << setw(20) << "Free" << endl;
        else
            cout << setw(10) << "$" << fixed << setprecision(2) << loc.chargingPrice << "/kWh" << endl;
    }
}
void EVCharging::listAdjacentChargingStations() {
    string inputName;
    cout << "\nEnter the name of the location: ";
    cin.ignore();
    getline(cin, inputName);

    int index = -1;
    for (const auto& entry : locations) {
        if (entry.second.locationName == inputName) {
            index = entry.first;
            break;
        }
    }

    if (index == -1) {
        cout << "Location not found. Please try again.\n";
        return;
    }

    list<int> adjList = weightedGraph->getAdjancencyList(index);

    cout << "\nAdjacent locations with charging stations:\n";
    bool found = false;
    for (int adj : adjList) {
        Location loc = locations[adj];
        if (loc.chargerInstalled) {
            found = true;
            cout << " - Location Name: " << loc.locationName;
            if (loc.chargingPrice == 0)
                cout << " - Charging Price: Free\n";
            else
                cout << " - Charging Price: $" << fixed << setprecision(2) << loc.chargingPrice << "/kWh\n";
        }
    }

    if (!found) {
        cout << "No adjacent locations have a charging station.\n";
    }
}
void EVCharging::findNearestChargingStation() {
    string inputName;
    cout << "\nEnter the name of the current location: ";
    cin.ignore();
    getline(cin, inputName);

    int srcIndex = -1;
    for (const auto& entry : locations) {
        if (entry.second.locationName == inputName) {
            srcIndex = entry.first;
            break;
        }
    }

    if (srcIndex == -1) {
        cout << "Location not found. Please try again.\n";
        return;
    }

    double* shortest = new double[numberOfLocations];
    int* pred = new int[numberOfLocations];
    weightedGraph->shortestPath(srcIndex, shortest, pred);

    double minDistance = DBL_MAX;
    int nearestIndex = -1;

    for (int i = 0; i < numberOfLocations; i++) {
        if (i == srcIndex) continue;
        if (locations[i].chargerInstalled && shortest[i] < minDistance) {
            minDistance = shortest[i];
            nearestIndex = i;
        }
    }

    if (nearestIndex == -1) {
        cout << "No reachable charging station found.\n";
    } else {
        const Location& nearest = locations[nearestIndex];
        cout << "\nNearest charging station to " << inputName << ":\n";
        cout << " - Location Name: " << nearest.locationName << endl;
        cout << " - Distance: " << fixed << setprecision(2) << minDistance << " km" << endl;
        if (nearest.chargingPrice == 0)
            cout << " - Charging Price: Free\n";
        else
            cout << " - Charging Price: $" << fixed << setprecision(2) << nearest.chargingPrice << "/kWh\n";
    }

    delete[] shortest;
    delete[] pred;
}
void EVCharging::findCheapestTotalCostChargingStation() {
    string inputName;
    cout << "\nEnter the name of the current location: ";
    cin.ignore();
    getline(cin, inputName);

    int srcIndex = -1;
    for (const auto& entry : locations) {
        if (entry.second.locationName == inputName) {
            srcIndex = entry.first;
            break;
        }
    }

    if (srcIndex == -1) {
        cout << "Location not found. Please try again.\n";
        return;
    }

    srand(time(NULL));
    int chargeAmount = rand() % 51 + 10; // 10 to 60

    double* shortest = new double[numberOfLocations];
    int* pred = new int[numberOfLocations];
    weightedGraph->shortestPath(srcIndex, shortest, pred);

    double minTotalCost = DBL_MAX;
    int bestIndex = -1;
    double bestDistance = 0;

    for (int i = 0; i < numberOfLocations; i++) {
        if (i == srcIndex) continue;
        const Location& loc = locations[i];

        if (loc.chargerInstalled && shortest[i] < DBL_MAX) {
            double travelCost = 2 * shortest[i] * 0.28;
            double chargeCost = chargeAmount * loc.chargingPrice;
            double totalCost = travelCost + chargeCost;

            if (totalCost < minTotalCost) {
                minTotalCost = totalCost;
                bestIndex = i;
                bestDistance = shortest[i];
            }
        }
    }

    if (bestIndex == -1) {
        cout << "No reachable charging station found.\n";
    } else {
        const Location& best = locations[bestIndex];
        cout << "\nBest location to charge based on total cost from " << inputName << ":\n";
        cout << " - Location Name: " << best.locationName << endl;
        cout << " - Round-trip Distance: " << fixed << setprecision(2) << (2 * bestDistance) << " km" << endl;
        cout << " - Charging Price: $" << fixed << setprecision(2) << best.chargingPrice << "/kWh" << endl;
        cout << " - Charge Amount: " << chargeAmount << " kWh" << endl;
        cout << " - Total Cost: $" << fixed << setprecision(2) << minTotalCost << endl;
    }

    delete[] shortest;
    delete[] pred;
}
void EVCharging::findMinimumCostPathWithCharging() {
    string originName, destName;
    int chargeAmount;

    cout << "\nEnter the origin location: ";
    cin.ignore();
    getline(cin, originName);

    cout << "Enter the destination location: ";
    getline(cin, destName);

    cout << "Enter the amount of power to charge (kWh): ";
    cin >> chargeAmount;

    int origin = -1, dest = -1;
    for (const auto& entry : locations) {
        if (entry.second.locationName == originName) origin = entry.first;
        if (entry.second.locationName == destName) dest = entry.first;
    }

    if (origin == -1 || dest == -1) {
        cout << "Invalid origin or destination.\n";
        return;
    }

    double* dist = new double[numberOfLocations];
    int* pred = new int[numberOfLocations];
    weightedGraph->shortestPath(origin, dist, pred);

    vector<int> path;
    int crawl = dest;
    path.push_back(crawl);
    while (pred[crawl] != origin && pred[crawl] != -1) {
        path.push_back(pred[crawl]);
        crawl = pred[crawl];
    }
    path.push_back(origin);
    reverse(path.begin(), path.end());

    double minCost = DBL_MAX;
    int bestStation = -1;
    double bestTravelDist = 0;

    for (int i = 0; i < path.size(); i++) {
        int node = path[i];
        const Location& loc = locations[node];
        if (i != origin && loc.chargerInstalled) {

            double travelDist = dist[node];
            double travelCost = travelDist * 0.28;
            double chargeCost = chargeAmount * loc.chargingPrice;
            double totalCost = travelCost + chargeCost;

            if (totalCost < minCost) {
                minCost = totalCost;
                bestStation = node;
                bestTravelDist = travelDist;
            }
        }
    }

    if (bestStation == -1) {
        cout << "No charging station found along the path.\n";
    } else {
        const Location& best = locations[bestStation];
        cout << "\nBest charging plan from " << originName << " to " << destName << ":\n";
        cout << " - Charge at: " << best.locationName << endl;
        cout << " - Charging Price: $" << fixed << setprecision(2) << best.chargingPrice << "/kWh\n";
        cout << " - Distance to charge point: " << fixed << setprecision(2) << bestTravelDist << " km\n";
        cout << " - Total Cost (Travel + Charging): $" << fixed << setprecision(2) << minCost << endl;
    }

    delete[] dist;
    delete[] pred;
}
void EVCharging::generateAndSaveChargingDemandsToFile(const string& outputFile) {
    const int demandCount = 100;
    srand(time(NULL));
    ofstream out(outputFile);

    if (!out.is_open()) {
        cerr << "Failed to open output file.\n";
        return;
    }

    demands.clear();

    for (int d = 0; d < demandCount; d++) {
        int origin, destination;
        do {
            origin = rand() % numberOfLocations;
            destination = rand() % numberOfLocations;
        } while (origin == destination);

        int chargeAmount = rand() % 51 + 10;

        double* dist = new double[numberOfLocations];
        int* pred = new int[numberOfLocations];
        weightedGraph->shortestPath(origin, dist, pred);

        vector<int> path;
        int crawl = destination;
        path.push_back(crawl);
        while (pred[crawl] != -1 && pred[crawl] != origin) {
            path.push_back(pred[crawl]);
            crawl = pred[crawl];
        }
        path.push_back(origin);
        reverse(path.begin(), path.end());

        double minCost = DBL_MAX;
        int bestStation = -1;
        double bestDistance = 0;

        for (int i = 0; i < path.size(); i++) {
            int node = path[i];
            if (node == origin || dist[node] == DBL_MAX) continue;

            const Location& loc = locations[node];
            if (loc.chargerInstalled) {
                double travelCost = dist[node] * 0.28;
                double chargeCost = chargeAmount * loc.chargingPrice;
                double totalCost = travelCost + chargeCost;

                if (totalCost < minCost) {
                    minCost = totalCost;
                    bestStation = node;
                    bestDistance = dist[node];
                }
            }
        }

        out << "EV Demand #" << d + 1 << ":\n";
        out << " - Origin: " << locations[origin].locationName << "\n";
        out << " - Destination: " << locations[destination].locationName << "\n";
        out << " - Charge Amount: " << chargeAmount << " kWh\n";

        if (bestStation == -1 || dist[bestStation] == DBL_MAX) {
            out << " - No valid charging station found on route.\n";
        } else {
            const Location& station = locations[bestStation];
            out << " - Assigned Station: " << station.locationName << "\n";
            out << " - Distance: " << fixed << setprecision(2) << bestDistance << " km\n";
            out << " - Charging Price: $" << fixed << setprecision(2) << station.chargingPrice << "/kWh\n";
            out << " - Total Cost: $" << fixed << setprecision(2) << minCost << "\n";
        }

        out << "--------------------------------------------------\n";

        EVDemand evDemand;
        evDemand.originIndex = origin;
        evDemand.destinationIndex = destination;
        evDemand.chargeAmount = chargeAmount;
        demands.push_back(evDemand);

        delete[] dist;
        delete[] pred;
    }

    out.close();
    cout << " 100 charging demands generated and saved to file: " << outputFile << endl;
}

void EVCharging::recommendNewChargingStation() {
    vector<int> candidates;

    for (const auto& entry : locations) {
        if (!entry.second.chargerInstalled)
            candidates.push_back(entry.first);
    }

    if (candidates.empty()) {
        cout << "All locations already have charging stations.\n";
        return;
    }

    double bestAvgCost = DBL_MAX;
    int bestLocation = -1;

    for (int candidate : candidates) {
        bool originalStatus = locations[candidate].chargerInstalled;
        double originalPrice = locations[candidate].chargingPrice;
        locations[candidate].chargerInstalled = true;
        locations[candidate].chargingPrice = 0.0;

        double totalCost = 0;
        int validCount = 0;

        for (const auto& demand : demands) {
            int origin = demand.originIndex;
            int dest = demand.destinationIndex;
            int amount = demand.chargeAmount;

            double* dist = new double[numberOfLocations];
            int* pred = new int[numberOfLocations];
            weightedGraph->shortestPath(origin, dist, pred);

            double minCost = DBL_MAX;
            for (int i = 0; i < numberOfLocations; i++) {
                if (i == origin || dist[i] == DBL_MAX) continue;
                if (locations[i].chargerInstalled) {
                    double travelCost = dist[i] * 0.28;
                    double chargeCost = amount * locations[i].chargingPrice;
                    double totalCostTemp = travelCost + chargeCost;

                    if (totalCostTemp < minCost) {
                        minCost = totalCostTemp;
                    }
                }
            }

            if (minCost != DBL_MAX) {
                totalCost += minCost;
                validCount++;
            }

            delete[] dist;
            delete[] pred;
        }

        locations[candidate].chargerInstalled = originalStatus;
        locations[candidate].chargingPrice = originalPrice;

        if (validCount > 0) {
            double avgCost = totalCost / validCount;
            if (avgCost < bestAvgCost) {
                bestAvgCost = avgCost;
                bestLocation = candidate;
            }
        }
    }

    if (bestLocation != -1) {
        cout << " Recommended location for a new FREE charging station:\n";
        cout << " - Location: " << locations[bestLocation].locationName << endl;
        cout << " - Projected average cost per vehicle: $" << fixed << setprecision(2) << bestAvgCost << endl;
    } else {
        cout << "No valid recommendation found. Check that Task 8 has been executed and demands are valid.\n";
    }
}
void EVCharging::addLocation(const string& name) {
    Location newLoc;
    newLoc.index = numberOfLocations;
    newLoc.locationName = name;

    int hasCharger;
    cout << "Does it have a charging station? (1 = yes, 0 = no): ";
    cin >> hasCharger;

    newLoc.chargerInstalled = hasCharger == 1;

    if (newLoc.chargerInstalled) {
        cout << "Enter charging price (0 if free): ";
        cin >> newLoc.chargingPrice;
    } else {
        newLoc.chargingPrice = DBL_MAX;
    }

    locations[numberOfLocations] = newLoc;
    numberOfLocations++;
    weightedGraph->insertVertex();

    cout << " Location '" << name << "' added successfully.\n";
}


void EVCharging::removeLocation(const string& name) {
    int indexToRemove = -1;
    for (const auto& loc : locations) {
        if (loc.second.locationName == name) {
            indexToRemove = loc.first;
            break;
        }
    }

    if (indexToRemove == -1) {
        cout << " Location not found.\n";
        return;
    }

    weightedGraph->deleteVertex(indexToRemove);
    locations.erase(indexToRemove);
    numberOfLocations--;

    cout << "🗑 Location removed: " << name << endl;
}


#endif /* EVCHARGING_H_ */
