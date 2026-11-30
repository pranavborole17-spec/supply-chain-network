
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

#include "httplib.h"
#include "json.hpp"
#include "Network.h"
#include "Optimizer.h"

using namespace std;
using json = nlohmann::json;

SupplyChainNetwork network;
MinCostFlowOptimizer optimizer;

const string DATA_FILE = "../data/network.txt";

json getLocationsJSON() {
    json result = json::array();

    for (const auto& loc : network.getLocations()) {
        json item;

        item["id"] = loc->getId();
        item["name"] = loc->getName();

        if (auto f = dynamic_cast<Factory*>(loc.get())) {
            item["type"] = "Factory";
            item["capacity"] = f->getCapacity();
        }
        else if (auto w = dynamic_cast<Warehouse*>(loc.get())) {
            item["type"] = "Warehouse";
            item["capacity"] = w->getCapacity();
            item["stock"] = w->getStock();
        }
        else if (auto s = dynamic_cast<RetailStore*>(loc.get())) {
            item["type"] = "Retail Store";
            item["demand"] = s->getDemand();
        }

        result.push_back(item);
    }

    return result;
}

json getRoutesJSON() {
    json result = json::array();

    const auto& routes = network.getRoutes();

    for (int i = 0; i < routes.size(); i++) {
        const auto& r = routes[i];

        json item;

        item["source"] = r.getSource();
        item["destination"] = r.getDestination();
        item["cost"] = r.getCost();
        item["capacity"] = r.getCapacity();

        item["allocated"] =
            optimizer.hasResults()
            ? optimizer.getRouteAllocation(i)
            : 0;

        result.push_back(item);
    }

    return result;
}

json getSummaryJSON() {
    int factories = 0;
    int warehouses = 0;
    int stores = 0;
    int production = 0;
    int demand = 0;

    for (const auto& loc : network.getLocations()) {
        if (auto f = dynamic_cast<Factory*>(loc.get())) {
            factories++;
            production += f->getCapacity();
        }
        else if (dynamic_cast<Warehouse*>(loc.get())) {
            warehouses++;
        }
        else if (auto s = dynamic_cast<RetailStore*>(loc.get())) {
            stores++;
            demand += s->getDemand();
        }
    }

    json result;

    result["factories"] = factories;
    result["warehouses"] = warehouses;
    result["stores"] = stores;
    result["routes"] = network.getRoutes().size();
    result["totalLocations"] = network.getLocations().size();
    result["totalRoutes"] = network.getRoutes().size();
    result["productionCapacity"] = production;
    result["totalDemand"] = demand;
    result["totalCost"] = optimizer.hasResults()
        ? json(optimizer.getTotalCost())
        : json(nullptr);

    return result;
}

int main() {

    if (filesystem::exists(DATA_FILE)) {
        network.loadFromFile(DATA_FILE);
    }

    httplib::Server server;

    // Test server
    server.Get("/api/health", [](const httplib::Request& req,
                                 httplib::Response& res) {
        res.set_content(
            R"({"status":"Supply Chain Backend Running"})",
            "application/json"
        );
    });

    // Get all locations
    server.Get("/api/locations", [](const httplib::Request& req,
                                   httplib::Response& res) {
        res.set_content(
            getLocationsJSON().dump(4),
            "application/json"
        );
    });

    // Get all routes
    server.Get("/api/routes", [](const httplib::Request& req,
                                httplib::Response& res) {
        res.set_content(
            getRoutesJSON().dump(4),
            "application/json"
        );
    });

    // Get dashboard summary
    server.Get("/api/summary", [](const httplib::Request& req,
                                 httplib::Response& res) {
        res.set_content(
            getSummaryJSON().dump(4),
            "application/json"
        );
    });

    // Add factory
    server.Post("/api/factories", [](const httplib::Request& req,
                                    httplib::Response& res) {
        try {
            json data = json::parse(req.body);

            string name = data.at("name").get<string>();
            int capacity = data.at("capacity").get<int>();

            if (name.empty() || capacity <= 0) {
                res.status = 400;
                res.set_content(
                    R"({"error":"Invalid factory details"})",
                    "application/json"
                );
                return;
            }

            int oldSize = network.getLocations().size();

            network.addFactory(name, capacity);

            if (network.getLocations().size() == oldSize) {
                res.status = 400;
                return;
            }

            network.saveToFile(DATA_FILE);
            optimizer = MinCostFlowOptimizer();

            res.set_content(
                R"({"message":"Factory added successfully"})",
                "application/json"
            );
        }
        catch (...) {
            res.status = 400;
            res.set_content(
                R"({"error":"Invalid request data"})",
                "application/json"
            );
        }
    });

    // Add warehouse
    server.Post("/api/warehouses", [](const httplib::Request& req,
                                     httplib::Response& res) {
        try {
            json data = json::parse(req.body);

            string name = data.at("name").get<string>();
            int capacity = data.at("capacity").get<int>();

            if (name.empty() || capacity <= 0) {
                res.status = 400;
                return;
            }

            int oldSize = network.getLocations().size();

            network.addWarehouse(name, capacity);

            if (network.getLocations().size() == oldSize) {
                res.status = 400;
                return;
            }

            network.saveToFile(DATA_FILE);
            optimizer = MinCostFlowOptimizer();

            res.set_content(
                R"({"message":"Warehouse added successfully"})",
                "application/json"
            );
        }
        catch (...) {
            res.status = 400;
        }
    });

    // Add retail store
    server.Post("/api/stores", [](const httplib::Request& req,
                                 httplib::Response& res) {
        try {
            json data = json::parse(req.body);

            string name = data.at("name").get<string>();
            int demand = data.at("demand").get<int>();

            if (name.empty() || demand <= 0) {
                res.status = 400;
                return;
            }

            int oldSize = network.getLocations().size();

            network.addRetailStore(name, demand);

            if (network.getLocations().size() == oldSize) {
                res.status = 400;
                return;
            }

            network.saveToFile(DATA_FILE);
            optimizer = MinCostFlowOptimizer();

            res.set_content(
                R"({"message":"Retail store added successfully"})",
                "application/json"
            );
        }
        catch (...) {
            res.status = 400;
        }
    });

    // Add transportation route
    server.Post("/api/routes", [](const httplib::Request& req,
                                 httplib::Response& res) {
        try {
            json data = json::parse(req.body);

            int source = data.at("source").get<int>();
            int destination = data.at("destination").get<int>();
            int cost = data.at("cost").get<int>();
            int capacity = data.at("capacity").get<int>();

            int oldSize = network.getRoutes().size();

            network.addRoute(
                source, destination, cost, capacity
            );

            if (network.getRoutes().size() == oldSize) {
                res.status = 400;
                res.set_content(
                    R"({"error":"Invalid route details or connection"})",
                    "application/json"
                );
                return;
            }

            network.saveToFile(DATA_FILE);
            optimizer = MinCostFlowOptimizer();

            res.set_content(
                R"({"message":"Route added successfully"})",
                "application/json"
            );
        }
        catch (...) {
            res.status = 400;
        }
    });

    // Run Min-Cost Flow optimization
    server.Post("/api/optimize", [](const httplib::Request& req,
                                   httplib::Response& res) {
        optimizer.optimize(network);

        if (!optimizer.hasResults()) {
            res.status = 400;
            res.set_content(
                R"({"error":"Optimization failed"})",
                "application/json"
            );
            return;
        }

        json result;

        result["totalDemand"] = optimizer.getTotalDemand();
        result["totalDelivered"] = optimizer.getTotalFlow();

        result["unfulfilledDemand"] =
            optimizer.getTotalDemand() - optimizer.getTotalFlow();

        result["totalCost"] = optimizer.getTotalCost();
        result["routes"] = getRoutesJSON();

        res.set_content(result.dump(4), "application/json");
    });

    // Serve frontend files
    if (!server.set_mount_point("/", "../frontend")) {
        cerr << "Frontend folder could not be mounted!" << endl;
    }

   cout << "====================================" << endl;
cout << " SUPPLY CHAIN WEB SERVER" << endl;
cout << "====================================" << endl;

cout << "Starting server..." << endl;

if (!server.listen("127.0.0.1", 8080)) {
    cerr << "ERROR: Failed to start server on port 8080!" << endl;
    return 1;
}


return 0;
}