
#ifndef H_weightedGraph
#define H_weightedGraph

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cfloat>
#include <list>
#include <vector>
#include <string>

using namespace std;

class WeightedGraphType {
protected:
    int gSize;
    list<int>* graph;
    double** weights;
    int maxSize;

public:
    WeightedGraphType(int size = 0);
    ~WeightedGraphType();

    void shortestPath(int vertex, double distance[], int pred[]);
    list<int> getAdjancencyList(int index) { return graph[index]; }
    double getWeight(int i, int j) { return weights[i][j]; }

    void printAdjacencyList();
    void printAdjacencyMatrix();

    // Task 10: Insert/Delete
    void insertVertex();
    void deleteVertex(int vertexIndex);

};

WeightedGraphType::WeightedGraphType(int size) {
    gSize = size;
    maxSize = 50; // Hardcoded limit for maximum possible vertices

    graph = new list<int>[maxSize];
    weights = new double*[maxSize];
    for (int i = 0; i < maxSize; i++) {
        weights[i] = new double[maxSize];
        for (int j = 0; j < maxSize; j++) {
            weights[i][j] = DBL_MAX;
        }
    }

    ifstream infile("Weights.txt");
    if (!infile) {
        cout << "Cannot open input file." << endl;
        return;
    }

    for (int i = 0; i < gSize; i++) {
        for (int j = 0; j < gSize; j++) {
            double value;
            infile >> value;
            if (value != 0) {
                weights[i][j] = value;
                graph[i].push_back(j);
            }
        }
    }
    infile.close();
}

WeightedGraphType::~WeightedGraphType() {
    for (int i = 0; i < maxSize; i++) delete[] weights[i];
    delete[] weights;
    delete[] graph;
}

void WeightedGraphType::printAdjacencyMatrix() {
    cout << "\nAdjacency Matrix" << endl;
    for (int i = 0; i < gSize; i++) {
        for (int j = 0; j < gSize; j++) {
            cout << setw(8) << (weights[i][j] == DBL_MAX ? 0.0 : weights[i][j]);
        }
        cout << endl;
    }
}

void WeightedGraphType::printAdjacencyList() {
    cout << "\nAdjacency List" << endl;
    for (int index = 0; index < gSize; index++) {
        cout << index << ": ";
        for (int v : graph[index]) cout << v << " ";
        cout << endl;
    }
    cout << endl;
}

void WeightedGraphType::shortestPath(int vertex, double distance[], int pred[]) {
    bool* visited = new bool[gSize];

    for (int j = 0; j < gSize; j++) {
        distance[j] = weights[vertex][j];
        pred[j] = vertex;
        visited[j] = false;
    }

    distance[vertex] = 0;
    visited[vertex] = true;

    for (int i = 0; i < gSize - 1; i++) {
        double minDist = DBL_MAX;
        int u = vertex;

        for (int j = 0; j < gSize; j++) {
            if (!visited[j] && distance[j] < minDist) {
                u = j;
                minDist = distance[j];
            }
        }

        visited[u] = true;

        for (int k = 0; k < gSize; k++) {
            if (!visited[k] && weights[u][k] != DBL_MAX && distance[u] + weights[u][k] < distance[k]) {
                distance[k] = distance[u] + weights[u][k];
                pred[k] = u;
            }
        }
    }

    delete[] visited;
}

// Task 10 Implementation
void WeightedGraphType::insertVertex() {
    if (gSize >= maxSize) {
        cout << "Graph has reached maximum capacity." << endl;
        return;
    }
    // New vertex will be at gSize index with no connections
    gSize++;
    cout << "Vertex " << (gSize - 1) << " inserted." << endl;
}

void WeightedGraphType::deleteVertex(int index) {
    if (index >= gSize) {
        cout << "Invalid vertex index." << endl;
        return;
    }
    for (int i = 0; i < gSize; i++) {
        weights[i][index] = DBL_MAX;
        weights[index][i] = DBL_MAX;
        graph[i].remove(index);
    }
    graph[index].clear();
    cout << "Vertex " << index << " disconnected from the graph." << endl;
}



#endif
