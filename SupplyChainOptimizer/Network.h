#ifndef NETWORK_H
#define NETWORK_H

#include <fstream>
#include <iomanip>
#include "Models.h"
#include "Route.h"
#include <vector>
#include <memory>

class SupplyChainNetwork {
private:
    vector<unique_ptr<Location>> locations;
    vector<Route> routes;
    vector<vector<int>> adjacencyList;
    int nextId = 1;

    bool validId(int id) const {
        return id >= 1 && id < nextId;
    }

public:
    void addFactory(string name, int capacity) {
        if (capacity <= 0) {
            cout << "Capacity must be greater than zero.\n";
            return;
        }

        locations.push_back(
            make_unique<Factory>(nextId++, name, capacity)
        );
        adjacencyList.push_back({});
        cout << "Factory added successfully! ID: " << nextId - 1 << endl;
    }

    void addWarehouse(string name, int capacity) {
        if (capacity <= 0) {
            cout << "Capacity must be greater than zero.\n";
            return;
        }

        locations.push_back(
            make_unique<Warehouse>(nextId++, name, capacity)
        );
        adjacencyList.push_back({});
        cout << "Warehouse added successfully! ID: " << nextId - 1 << endl;
    }

    void addRetailStore(string name, int demand) {
        if (demand <= 0) {
            cout << "Demand must be greater than zero.\n";
            return;
        }

        locations.push_back(
            make_unique<RetailStore>(nextId++, name, demand)
        );
        adjacencyList.push_back({});
        cout << "Retail store added successfully! ID: " << nextId - 1 << endl;
    }

    void addRoute(int source, int destination, int cost, int capacity) {
        if (!validId(source) || !validId(destination)) {
            cout << "Invalid location ID!\n";
            return;
        }

        if (source == destination || cost < 0 || capacity <= 0) {
            cout << "Invalid route details!\n";
            return;
        }

        Location* from = locations[source - 1].get();
        Location* to = locations[destination - 1].get();

        bool validConnection =
            (dynamic_cast<Factory*>(from) &&
             dynamic_cast<Warehouse*>(to)) ||
            (dynamic_cast<Warehouse*>(from) &&
             dynamic_cast<RetailStore*>(to));

        if (!validConnection) {
            cout << "Invalid connection! Use Factory -> Warehouse "
                 << "or Warehouse -> Retail Store.\n";
            return;
        }

        for (const Route& route : routes) {
            if (route.getSource() == source &&
                route.getDestination() == destination) {
                cout << "This route already exists!\n";
                return;
            }
        }

        routes.emplace_back(source, destination, cost, capacity);

        int routeIndex = routes.size() - 1;
        adjacencyList[source - 1].push_back(routeIndex);

        cout << "Route added successfully!\n";
    }

    void displayNetwork() const {
        if (locations.empty()) {
            cout << "\nNo locations available.\n";
            return;
        }

        cout << "\n========== SUPPLY CHAIN LOCATIONS ==========\n";

        for (const auto& location : locations) {
            location->display();
        }
    }

    void displayRoutes() const {
        if (routes.empty()) {
            cout << "\nNo routes available.\n";
            return;
        }

        cout << "\n========== TRANSPORTATION ROUTES ==========\n";

        for (const Route& route : routes) {
            route.display();
        }
    }

    void displayAdjacencyList() const {
        cout << "\n========== ADJACENCY LIST ==========\n";

        for (int i = 0; i < locations.size(); i++) {
            cout << locations[i]->getName() << " : ";

            for (int index : adjacencyList[i]) {
                cout << routes[index].getDestination() << " ";
            }

            cout << endl;
        }
    }

    void displaySummary() const {
        int factories = 0;
        int warehouses = 0;
        int stores = 0;
        int totalCapacity = 0;
        int totalDemand = 0;

        for (const auto& location : locations) {
            if (auto f = dynamic_cast<Factory*>(location.get())) {
                factories++;
                totalCapacity += f->getCapacity();
            }
            else if (dynamic_cast<Warehouse*>(location.get())) {
                warehouses++;
            }
            else if (auto s = dynamic_cast<RetailStore*>(location.get())) {
                stores++;
                totalDemand += s->getDemand();
            }
        }
        

        cout << "\n========== NETWORK SUMMARY ==========\n";
        cout << "Total Factories: " << factories << endl;
        cout << "Total Warehouses: " << warehouses << endl;
        cout << "Total Retail Stores: " << stores << endl;
        cout << "Total Routes: " << routes.size() << endl;
        cout << "Total Production Capacity: " << totalCapacity << endl;
        cout << "Total Customer Demand: " << totalDemand << endl;
    }
    const vector<unique_ptr<Location>>& getLocations() const {
    return locations;
}

const vector<Route>& getRoutes() const {
    return routes;
}
bool saveToFile(string filename) const {
    ofstream file(filename);

    if (!file) {
        cout << "Unable to save network!\n";
        return false;
    }

    for (const auto& location : locations) {
        if (auto f = dynamic_cast<Factory*>(location.get())) {
            file << "F " << quoted(f->getName()) << " "
                 << f->getCapacity() << endl;
        }
        else if (auto w = dynamic_cast<Warehouse*>(location.get())) {
            file << "W " << quoted(w->getName()) << " "
                 << w->getCapacity() << " "
                 << w->getStock() << endl;
        }
        else if (auto s = dynamic_cast<RetailStore*>(location.get())) {
            file << "S " << quoted(s->getName()) << " "
                 << s->getDemand() << endl;
        }
    }

    for (const Route& route : routes) {
        file << "R " << route.getSource() << " "
             << route.getDestination() << " "
             << route.getCost() << " "
             << route.getCapacity() << endl;
    }

    cout << "Network saved successfully!\n";
    return true;
}

bool loadFromFile(string filename) {
    ifstream file(filename);

    if (!file) {
        cout << "Unable to open file!\n";
        return false;
    }

    locations.clear();
    routes.clear();
    adjacencyList.clear();
    nextId = 1;

    char type;

    while (file >> type) {
        if (type == 'F') {
            string name;
            int capacity;

            if (!(file >> quoted(name) >> capacity))
                return false;

            addFactory(name, capacity);
        }
        else if (type == 'W') {
            string name;
            int capacity, stock;

            if (!(file >> quoted(name) >> capacity >> stock))
                return false;

            locations.push_back(
                make_unique<Warehouse>(nextId++, name, capacity, stock)
            );
            adjacencyList.push_back({});
        }
        else if (type == 'S') {
            string name;
            int demand;

            if (!(file >> quoted(name) >> demand))
                return false;

            addRetailStore(name, demand);
        }
        else if (type == 'R') {
            int source, destination, cost, capacity;

            if (!(file >> source >> destination >> cost >> capacity))
                return false;

            addRoute(source, destination, cost, capacity);
        }
        else {
            cout << "Invalid file format!\n";
            return false;
        }
    }

    cout << "Network loaded successfully!\n";
    return true;
}
};

#endif