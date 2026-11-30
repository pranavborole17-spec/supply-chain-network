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

The C++ server serves both the frontend and the JSON API. The frontend calls
the API on the same origin, so open it through the running backend rather than
opening `frontend\index.html` directly.

## Run

From the `SupplyChainWeb\backend` directory, compile and start the server:

```powershell
g++ -std=c++17 server.cpp -o server.exe
.\server.exe
```

Open [http://127.0.0.1:8080](http://127.0.0.1:8080). The server loads and saves
network data in `SupplyChainWeb\data\network.txt`.

The frontend uses these API endpoints:

- `GET /api/health`, `/api/locations`, `/api/routes`, `/api/summary`
- `POST /api/factories`, `/api/warehouses`, `/api/stores`, `/api/routes`
- `POST /api/optimize`

- 
---

## Class Overview

| Class | Responsibility |
|---|---|
| `Location` | Abstract base class for all network nodes |
| `Factory` | Stores production capacity |
| `Warehouse` | Stores storage capacity and current stock |
| `RetailStore` | Stores product demand |
| `Route` | Represents a directed transportation edge |
| `SupplyChainNetwork` | Manages locations, routes, adjacency list, file I/O |
| `MinCostFlowOptimizer` | Runs the Min-Cost Max-Flow optimization |
| `ReportGenerator` | Produces utilization and cost reports |

---

## How the Optimization Works

The optimizer builds a flow network:

- **Source** → Factory (edge capacity = factory capacity)
- Factory → Warehouse / Warehouse → Store (edge capacity = route capacity, cost = transport cost)
- Store → **Sink** (edge capacity = store demand)

It then repeatedly finds the shortest (cheapest) augmenting path using Bellman-Ford and pushes flow along it until no more paths exist. This yields the **maximum deliverable quantity at minimum transportation cost**.

---

## Getting Started

### Prerequisites

- A C++17-compatible compiler (g++, clang++, or MSVC)

### Compile

```bash
g++ -std=c++17 main.cpp -o main

