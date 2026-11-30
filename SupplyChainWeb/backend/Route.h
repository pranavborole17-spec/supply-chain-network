#ifndef ROUTE_H
#define ROUTE_H

#include <iostream>
using namespace std;

class Route {
private:
    int sourceId;
    int destinationId;
    int cost;
    int capacity;

public:
    Route(int source, int destination, int c, int cap)
        : sourceId(source), destinationId(destination),
          cost(c), capacity(cap) {}

    int getSource() const {
        return sourceId;
    }

    int getDestination() const {
        return destinationId;
    }

    int getCost() const {
        return cost;
    }

    int getCapacity() const {
        return capacity;
    }

    void display() const {
        cout << sourceId << " -> " << destinationId
             << " | Cost per unit: Rs." << cost
             << " | Route capacity: " << capacity << endl;
    }
};

#endif