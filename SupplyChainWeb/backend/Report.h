
#ifndef REPORT_H
#define REPORT_H

#include "Optimizer.h"
#include <iomanip>

class ReportGenerator {
public:
    void generateReport(
        const SupplyChainNetwork& network,
        const MinCostFlowOptimizer& optimizer
    ) {
        if (!optimizer.hasResults()) {
            cout << "Please run optimization first!\n";
            return;
        }

        const auto& locations = network.getLocations();
        const auto& routes = network.getRoutes();

        vector<int> incoming(locations.size(), 0);
        vector<int> outgoing(locations.size(), 0);

        for (int i = 0; i < routes.size(); i++) {
            int quantity = optimizer.getRouteAllocation(i);

            int source = routes[i].getSource() - 1;
            int destination = routes[i].getDestination() - 1;

            outgoing[source] += quantity;
            incoming[destination] += quantity;
        }

        cout << "\n========== FACTORY UTILIZATION ==========\n";

        for (const auto& location : locations) {
            if (auto f = dynamic_cast<Factory*>(location.get())) {
                int used = outgoing[f->getId() - 1];

                double utilization =
                    100.0 * used / f->getCapacity();

                cout << f->getName()
                     << " | Production: " << used
                     << "/" << f->getCapacity()
                     << " | Utilization: "
                     << fixed << setprecision(2)
                     << utilization << "%\n";
            }
        }

        cout << "\n========== WAREHOUSE UTILIZATION ==========\n";

        for (const auto& location : locations) {
            if (auto w = dynamic_cast<Warehouse*>(location.get())) {
                int used = incoming[w->getId() - 1];

                double utilization =
                    100.0 * used / w->getCapacity();

                cout << w->getName()
                     << " | Quantity handled: " << used
                     << "/" << w->getCapacity()
                     << " | Utilization: "
                     << fixed << setprecision(2)
                     << utilization << "%\n";
            }
        }

        cout << "\n========== STORE DEMAND SATISFACTION ==========\n";

        for (const auto& location : locations) {
            if (auto s = dynamic_cast<RetailStore*>(location.get())) {
                int delivered = incoming[s->getId() - 1];

                double satisfaction =
                    100.0 * delivered / s->getDemand();

                cout << s->getName()
                     << " | Delivered: " << delivered
                     << "/" << s->getDemand()
                     << " | Satisfaction: "
                     << fixed << setprecision(2)
                     << satisfaction << "%\n";
            }
        }

        cout << "\n========== COST REPORT ==========\n";

        cout << "Total Demand: "
             << optimizer.getTotalDemand() << endl;

        cout << "Total Delivered: "
             << optimizer.getTotalFlow() << endl;

        cout << "Unfulfilled Demand: "
             << optimizer.getTotalDemand()
                - optimizer.getTotalFlow() << endl;

        cout << "Total Transportation Cost: Rs."
             << optimizer.getTotalCost() << endl;
    }
};

#endif