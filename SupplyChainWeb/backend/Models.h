#ifndef MODELS_H
#define MODELS_H

#include <iostream>
#include <string>
using namespace std;

class Location {
protected:
    int id;
    string name;

public:
    Location(int i, string n) : id(i), name(n) {}

    virtual void display() const = 0;

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    virtual ~Location() {}
};

class Factory : public Location {
private:
    int productionCapacity;

public:
    Factory(int i, string n, int capacity)
        : Location(i, n), productionCapacity(capacity) {}

    int getCapacity() const {
        return productionCapacity;
    }

    void setCapacity(int capacity) {
        productionCapacity = capacity;
    }

    void display() const override {
        cout << "Factory ID: " << id
             << " | Name: " << name
             << " | Production Capacity: " << productionCapacity << endl;
    }
};

class Warehouse : public Location {
private:
    int storageCapacity;
    int currentStock;

public:
    Warehouse(int i, string n, int capacity, int stock = 0)
        : Location(i, n), storageCapacity(capacity), currentStock(stock) {}

    int getCapacity() const {
        return storageCapacity;
    }

    int getStock() const {
        return currentStock;
    }

    void setCapacity(int capacity) {
        storageCapacity = capacity;
    }

    void setStock(int stock) {
        currentStock = stock;
    }

    void display() const override {
        cout << "Warehouse ID: " << id
             << " | Name: " << name
             << " | Storage Capacity: " << storageCapacity
             << " | Current Stock: " << currentStock << endl;
    }
};

class RetailStore : public Location {
private:
    int demand;

public:
    RetailStore(int i, string n, int d)
        : Location(i, n), demand(d) {}

    int getDemand() const {
        return demand;
    }

    void setDemand(int d) {
        demand = d;
    }

    void display() const override {
        cout << "Store ID: " << id
             << " | Name: " << name
             << " | Product Demand: " << demand << endl;
    }
};

#endif