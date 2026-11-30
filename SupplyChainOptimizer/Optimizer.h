
#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "Network.h"
#include <vector>
#include <algorithm>
#include <climits>
#include <iostream>

using namespace std;

class MinCostFlowOptimizer {
private:
    struct Edge {
        int to;
        int rev;
        int capacity;
        int originalCapacity;
        int cost;
    };

    struct RouteReference {
        int routeIndex;
        int from;
        int edgeIndex;
    };

    vector<vector<Edge>> graph;
    vector<int> routeAllocations;

    int totalFlow = 0;
    int totalCost = 0;
    int totalDemand = 0;

    bool optimized = false;

    void addEdge(int u, int v, int capacity, int cost) {
        int forwardIndex = graph[u].size();
        int reverseIndex = graph[v].size();

        graph[u].push_back({
            v, reverseIndex, capacity, capacity, cost
        });

        graph[v].push_back({
            u, forwardIndex, 0, 0, -cost
        });
    }

public:
    void optimize(const SupplyChainNetwork& network) {
        const auto& locations = network.getLocations();
        const auto& routes = network.getRoutes();

        optimized = false;
        routeAllocations.assign(routes.size(), 0);

        totalFlow = 0;
        totalCost = 0;
        totalDemand = 0;

        int count = locations.size();

        if (count == 0) {
            cout << "Network is empty!\n";
            return;
        }

        vector<int> nodeIn(count + 1, -1);
        vector<int> nodeOut(count + 1, -1);

        int nextNode = 1;
        int source = 0;

        for (const auto& location : locations) {
            int id = location->getId();

            nodeIn[id] = nextNode++;

            if (dynamic_cast<Warehouse*>(location.get())) {
                nodeOut[id] = nextNode++;
            }
            else {
                nodeOut[id] = nodeIn[id];
            }
        }

        int sink = nextNode++;

        graph.clear();
        graph.resize(nextNode);

        for (const auto& location : locations) {

            if (auto f = dynamic_cast<Factory*>(location.get())) {
                addEdge(source, nodeIn[f->getId()],
                        f->getCapacity(), 0);
            }

            else if (auto w = dynamic_cast<Warehouse*>(location.get())) {
                addEdge(nodeIn[w->getId()], nodeOut[w->getId()],
                        w->getCapacity(), 0);
            }

            else if (auto s = dynamic_cast<RetailStore*>(location.get())) {
                addEdge(nodeIn[s->getId()], sink,
                        s->getDemand(), 0);

                totalDemand += s->getDemand();
            }
        }

        vector<RouteReference> references;

        for (int i = 0; i < routes.size(); i++) {
            const Route& route = routes[i];

            int u = nodeOut[route.getSource()];
            int v = nodeIn[route.getDestination()];

            int edgeIndex = graph[u].size();

            addEdge(u, v, route.getCapacity(), route.getCost());

            references.push_back({i, u, edgeIndex});
        }

        int n = graph.size();

        while (true) {
            vector<int> dist(n, INT_MAX);
            vector<int> parentNode(n, -1);
            vector<int> parentEdge(n, -1);

            dist[source] = 0;

            for (int i = 0; i < n - 1; i++) {
                bool changed = false;

                for (int u = 0; u < n; u++) {
                    if (dist[u] == INT_MAX)
                        continue;

                    for (int j = 0; j < graph[u].size(); j++) {
                        Edge& e = graph[u][j];

                        if (e.capacity > 0 &&
                            dist[u] + e.cost < dist[e.to]) {

                            dist[e.to] = dist[u] + e.cost;
                            parentNode[e.to] = u;
                            parentEdge[e.to] = j;

                            changed = true;
                        }
                    }
                }

                if (!changed)
                    break;
            }

            if (dist[sink] == INT_MAX)
                break;

            int flow = INT_MAX;

            for (int v = sink; v != source; v = parentNode[v]) {
                if (parentNode[v] == -1) {
                    flow = 0;
                    break;
                }

                Edge& e = graph[parentNode[v]][parentEdge[v]];
                flow = min(flow, e.capacity);
            }

            if (flow == 0 || flow == INT_MAX)
                break;

            for (int v = sink; v != source; v = parentNode[v]) {
                int u = parentNode[v];
                int j = parentEdge[v];

                Edge& e = graph[u][j];

                e.capacity -= flow;
                graph[v][e.rev].capacity += flow;
            }

            totalFlow += flow;
            totalCost += flow * dist[sink];
        }

        for (const auto& ref : references) {
            const Edge& e = graph[ref.from][ref.edgeIndex];

            routeAllocations[ref.routeIndex] =
                e.originalCapacity - e.capacity;
        }

        optimized = true;

        cout << "\n========== OPTIMIZATION RESULTS ==========\n";

        cout << "Total Demand: " << totalDemand << endl;
        cout << "Quantity Delivered: " << totalFlow << endl;

        cout << "Unfulfilled Demand: "
             << totalDemand - totalFlow << endl;

        cout << "Minimum Transportation Cost: Rs."
             << totalCost << endl;

        cout << "\n========== ROUTE ALLOCATION ==========\n";

        for (const auto& ref : references) {
            const Edge& e = graph[ref.from][ref.edgeIndex];

            int used = e.originalCapacity - e.capacity;

            if (used > 0) {
                const Route& route = routes[ref.routeIndex];

                cout << route.getSource() << " -> "
                     << route.getDestination()
                     << " | Quantity: " << used
                     << " | Cost per unit: Rs."
                     << route.getCost()
                     << " | Total: Rs."
                     << used * route.getCost()
                     << endl;
            }
        }

        if (totalFlow == totalDemand) {
            cout << "\nAll customer demands satisfied!\n";
        }
        else {
            cout << "\nWarning: Some customer demand could not be satisfied.\n";
        }
    }
        bool hasResults() const {
        return optimized;
    }

    int getRouteAllocation(int index) const {
        if (index < 0 || index >= routeAllocations.size())
            return 0;

        return routeAllocations[index];
    }

    int getTotalDemand() const {
        return totalDemand;
    }

    int getTotalFlow() const {
        return totalFlow;
    }

    int getTotalCost() const {
        return totalCost;
    }
};

#endif