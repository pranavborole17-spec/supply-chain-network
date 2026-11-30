# Supply Chain Network Optimizer

A C++ console-based application that models a supply chain as a graph and optimizes product distribution from **factories → warehouses → retail stores** using the **Minimum Cost Maximum Flow** algorithm.

The system minimizes total transportation cost while respecting production capacities, warehouse storage limits, route capacities, and retail demand.

---

## Features

- Add and manage factories, warehouses, and retail stores
- Create transportation routes with per-unit cost and capacity
- Display the network, routes, adjacency list, and summary
- Optimize distribution using Minimum Cost Maximum Flow
- Generate detailed utilization and demand-satisfaction reports
- Save and load the network to/from a file (`network.txt`)

---

## Tech Stack

| Layer | Technology |
|---|---|
| Language | C++ (C++17) |
| Data Structure | Graph (adjacency list) |
| Algorithm | Minimum Cost Maximum Flow (Bellman-Ford based) |
| Storage | C++ file streams |
| Editor | Visual Studio Code |

---

## OOP Concepts Demonstrated

- Encapsulation
- Abstraction (abstract `Location` base class)
- Inheritance (`Factory`, `Warehouse`, `RetailStore` extend `Location`)
- Runtime polymorphism (virtual `display()`)
- Composition (`SupplyChainNetwork` owns locations and routes)
- Constructors / destructors
- Smart pointers (`std::unique_ptr`)

---

## Project Structure
