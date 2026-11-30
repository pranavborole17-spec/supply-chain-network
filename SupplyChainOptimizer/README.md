
# Supply Chain Network Optimizer

## 1. Project Overview

The Supply Chain Network Optimizer is a C++ console-based application designed to optimize the transportation of products from factories to warehouses and then to retail stores.

The system minimizes transportation costs while considering production capacities, warehouse storage capacities, route capacities, and customer demands.

## 2. Objectives

- Manage factories, warehouses, and retail stores.
- Create transportation routes between locations.
- Represent the supply chain using a graph.
- Optimize product distribution.
- Minimize transportation costs.
- Generate utilization and demand satisfaction reports.
- Save and load network information.

## 3. Technologies Used

- Programming Language: C++
- Standard: C++17
- IDE: Visual Studio Code
- Data Structure: Graph using Adjacency List
- Algorithm: Minimum Cost Maximum Flow
- File Handling: C++ File Streams

## 4. OOP Concepts Used

1. Encapsulation
2. Abstraction
3. Inheritance
4. Runtime Polymorphism
5. Composition
6. Constructors and Destructors
7. Dynamic Memory Management

## 5. Main Classes

- Location: Abstract base class.
- Factory: Stores production capacity.
- Warehouse: Stores storage capacity and stock.
- RetailStore: Stores customer demand.
- Route: Represents a transportation connection.
- SupplyChainNetwork: Manages locations and routes.
- MinCostFlowOptimizer: Optimizes product distribution.
- ReportGenerator: Generates optimization reports.

## 6. Optimization Algorithm

The application uses the Minimum Cost Maximum Flow algorithm.

It finds the maximum quantity that can be delivered while minimizing the transportation cost for that quantity.

The algorithm considers:
- Factory production capacity.
- Warehouse capacity.
- Transportation route capacity.
- Retail store demand.

## 7. How to Compile

Open the project folder in VS Code.

Run:

g++ -std=c++17 main.cpp -o main

Then execute:

.\main

## 8. Conclusion

The project demonstrates how object-oriented programming, graph data structures, and optimization algorithms can be combined to solve a practical supply chain distribution problem.