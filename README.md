# EV Charging Network – Graph Algorithm Project

This project models an electric vehicle (EV) charging network using **graphs and Dijkstra's algorithm in C++**.  
It was originally developed as part of a Data Structures & Algorithms / Algorithms & Programming assignment.

## Features (Menu Tasks)

The `main()` program presents a console menu with the following tasks:

1. **Print location information**
    - Lists all locations with:
        - index
        - name
        - whether a charger is installed
        - charging price (free / N/A / $ per kWh)

2. **Print adjacency matrix**
    - Shows the weighted graph of locations.
    - Uses `0` to mean *no direct connection*, otherwise the distance between locations.

3. **List all charging stations in ascending order of charging price**
    - Filters locations where `chargerInstalled == true`
    - Sorts them by `chargingPrice` using `std::sort` and a lambda.

4. **List adjacent charging stations**
    - User enters a location name.
    - Looks at its adjacency list and prints only neighbours that have a charger.

5. **Find the nearest charging station (excluding the current location)**
    - Runs `shortestPath()` (Dijkstra) from the current location.
    - Finds the closest *reachable* node that has a charging station.

6. **Find the cheapest charging station based on total cost**
    - Generates a random charge amount (10–60 kWh).
    - For each reachable charging station:
        - travel cost = `2 * distance * 0.28`
        - charging cost = `chargeAmount * chargingPrice`
    - Picks the station with the minimal total cost.

7. **Find the cheapest charging station between origin and destination**
    - User enters origin, destination, and charge amount.
    - Uses shortest-path distances from origin.
    - Considers chargers *along the path* and computes:
        - travel cost + charging cost
    - Picks the best station to stop at.

8. **Generate 100 EV charging demands and save to file**
    - Randomly generates 100 demands:
        - random origin and destination (not equal)
        - random charge amount (10–60 kWh)
    - For each demand, uses `shortestPath()` and assigns the best station.
    - Writes a detailed report to e.g. `charging_results.txt`.
    - Also stores demands in memory for later analysis (Task 9).

9. **Recommend the best location for a new free charging station**
    - Considers all locations without a charger as candidates.
    - Tentatively marks each candidate as a *free* charger.
    - Re-calculates the cost of all stored demands (from Task 8).
    - Picks the location that gives the **lowest average cost per vehicle**.

10. **Edit the graph (insert/delete vertex/edge)**
    - Currently supports:
        - adding a new location (`insertVertex()` + location details)
        - removing a location (`deleteVertex()` and erasing from the map)

0. **Quit**

## Data Structures & Algorithms

- **Graph Representation**
    - Adjacency list: `std::list<int>* graph`
    - Weight matrix: `double** weights` with `DBL_MAX` used as "no edge"

- **Shortest Path**
    - `WeightedGraphType::shortestPath(int vertex, double distance[], int pred[])`
    - Classic Dijkstra’s algorithm using arrays and a visited set

- **Location Management**
    - `std::map<int, Location> locations` indexed by `Location::index`
    - `Location` struct includes:
        - `index`, `locationName`, `chargerInstalled`, `chargingPrice`
    - Overloaded `printLocation()` for formatted table output
    - Overloaded `operator<` for comparisons by `chargingPrice`

- **Demand Modelling**
    - `struct EVDemand` with `originIndex`, `destinationIndex`, `chargeAmount`
    - `std::vector<EVDemand> demands` used by Task 8 and Task 9

## Tech Stack

- C++14
- STL: `<map>`, `<list>`, `<vector>`, `<queue>`, `<algorithm>`, `<iomanip>`
- Basic file I/O via `<fstream>`
- Random numbers via `<cstdlib>` and `<ctime>`

## Build & Run

Simplest way (single translation unit):

```bash
g++ -std=gnu++14 EVChargingApp.cpp -o EVChargingApp
./EVChargingApp   # on Windows: .\EVChargingApp.exe
