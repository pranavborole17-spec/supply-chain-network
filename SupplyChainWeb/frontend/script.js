
const API = "/api";

// ==========================================
// 1. COMMON API FUNCTIONS
// ==========================================

async function requestData(endpoint, options) {
    const response = await fetch(`${API}/${endpoint}`, options);
    let data;

    try {
        data = await response.json();
    } catch (error) {
        if (response.ok) {
            throw new Error("The backend returned an invalid response.");
        }
        data = {};
    }

    if (!response.ok) {
        throw new Error(data.error || data.message || `Request failed: ${response.status}`);
    }

    return data;
}

async function getData(endpoint) {
    return requestData(endpoint);
}

function showValue(id, value) {
    document.getElementById(id).textContent = value ?? 0;
}

function getArray(data) {
    if (Array.isArray(data)) return data;

    if (data && Array.isArray(data.locations)) return data.locations;
    if (data && Array.isArray(data.routes)) return data.routes;

    return [];
}

// ==========================================
// 2. CHECK BACKEND CONNECTION
// ==========================================

async function checkServer() {
    const status = document.getElementById("serverStatus");

    try {
        await getData("health");

        status.textContent = "Backend Connected";
        status.style.background = "#15803d";
        return true;

    } catch (error) {
        status.textContent = "Backend Disconnected";
        status.style.background = "#dc2626";
        return false;
    }
}

// ==========================================
// 3. UPDATE ROUTE DROPDOWNS
// ==========================================

function updateRouteDropdowns(locations) {
    const sourceSelect = document.getElementById("routeSource");
    const destinationSelect = document.getElementById("routeDestination");

    sourceSelect.innerHTML =
        '<option value="">Select source location</option>';

    destinationSelect.innerHTML =
        '<option value="">Select destination location</option>';

    const sources = locations.filter(loc => {
        const type = loc.type ?? loc.Type;

        return type === "Factory" || type === "Warehouse";
    });

    const destinations = locations.filter(loc => {
        const type = loc.type ?? loc.Type;

        return type === "Warehouse" || type === "Retail Store";
    });

    sources.forEach(loc => {
        const id = loc.id ?? loc.ID;
        const name = loc.name ?? loc.Name;

        const option = document.createElement("option");

        option.value = id;
        option.textContent = `${name} (ID: ${id})`;

        sourceSelect.appendChild(option);
    });

    destinations.forEach(loc => {
        const id = loc.id ?? loc.ID;
        const name = loc.name ?? loc.Name;

        const option = document.createElement("option");

        option.value = id;
        option.textContent = `${name} (ID: ${id})`;

        destinationSelect.appendChild(option);
    });
}

// ==========================================
// 4. LOAD LOCATIONS
// ==========================================

async function loadLocations() {
    const data = await getData("locations");
    const locations = getArray(data);

    const table = document.getElementById("locationsTable");

    table.innerHTML = "";

    // Update route dropdowns
    updateRouteDropdowns(locations);

    if (locations.length === 0) {
        table.innerHTML =
            "<tr><td colspan='5'>No locations found</td></tr>";

        showValue("totalLocations", 0);
        return;
    }

    locations.forEach((loc, index) => {
        const row = document.createElement("tr");

        const type = loc.type ?? loc.Type ?? "N/A";

        let capacityDemand = "-";
        let stock = "-";

        if (type === "Factory") {
            capacityDemand =
                loc.capacity ?? loc.productionCapacity ?? "N/A";
        }
        else if (type === "Warehouse") {
            capacityDemand =
                loc.capacity ?? loc.storageCapacity ?? "N/A";

            stock =
                loc.stock ?? loc.currentStock ?? 0;
        }
        else if (type === "Retail Store") {
            capacityDemand =
                loc.demand ?? "N/A";
        }

        const values = [
            loc.id ?? loc.ID ?? index + 1,
            loc.name ?? loc.Name ?? "N/A",
            type,
            capacityDemand,
            stock
        ];

        values.forEach(value => {
            const cell = document.createElement("td");

            cell.textContent = value;
            row.appendChild(cell);
        });

        table.appendChild(row);
    });

    showValue("totalLocations", locations.length);
}
// ==========================================
// 5. LOAD ROUTES
// ==========================================

async function loadRoutes() {
    const data = await getData("routes");
    const routes = getArray(data);

    const table = document.getElementById("routesTable");

    table.innerHTML = "";

    if (routes.length === 0) {
        table.innerHTML =
            "<tr><td colspan='4'>No routes found</td></tr>";

        showValue("totalRoutes", 0);
        return;
    }

    routes.forEach(route => {
        const row = document.createElement("tr");

        const values = [
            route.source ?? route.from ?? "N/A",
            route.destination ?? route.to ?? "N/A",
            route.cost ?? "N/A",
            route.capacity ?? "N/A"
        ];

        values.forEach(value => {
            const cell = document.createElement("td");

            cell.textContent = value;
            row.appendChild(cell);
        });

        table.appendChild(row);
    });

    showValue("totalRoutes", routes.length);
}

// ==========================================
// 6. LOAD DASHBOARD SUMMARY
// ==========================================

async function loadSummary() {
    const data = await getData("summary");

    showValue(
        "totalLocations",
        data.totalLocations ??
            (Number(data.factories || 0) +
             Number(data.warehouses || 0) +
             Number(data.stores || 0))
    );
    showValue("totalRoutes", data.totalRoutes ?? data.routes);
    showValue("totalDemand", data.totalDemand);
    showValue("totalCost", data.totalCost ?? "—");
}

// ==========================================
// 7. ADD LOCATION
// ==========================================

async function addLocation(endpoint, formId, payload) {
    const message = document.getElementById("formMessage");
    const form = document.getElementById(formId);
    const button = form.querySelector("button");

    button.disabled = true;

    message.textContent = "Adding location...";
    message.style.color = "#2563eb";

    try {
        const data = await requestData(endpoint, {
            method: "POST",

            headers: {
                "Content-Type": "application/json"
            },

            body: JSON.stringify(payload)
        });

        message.textContent =
            data.message || "Location added successfully!";

        message.style.color = "#15803d";

        form.reset();

        await Promise.all([
            loadLocations(),
            loadSummary()
        ]);
        document.getElementById("optimizationResult").textContent =
            "Network changed. Run optimization again to see updated results.";

    } catch (error) {
        message.textContent = "Error: " + error.message;
        message.style.color = "#dc2626";

    } finally {
        button.disabled = false;
    }
}

// ==========================================
// 8. ADD TRANSPORTATION ROUTE
// ==========================================

async function addRoute(event) {
    event.preventDefault();

    const form = document.getElementById("routeForm");
    const button = form.querySelector("button");

    const message = document.getElementById("routeMessage");

    const source = Number(
        document.getElementById("routeSource").value
    );

    const destination = Number(
        document.getElementById("routeDestination").value
    );

    const cost = Number(
        document.getElementById("routeCost").value
    );

    const capacity = Number(
        document.getElementById("routeCapacity").value
    );

    // Validation

    if (
        !source ||
        !destination ||
        source === destination ||
        !Number.isFinite(cost) ||
        !Number.isFinite(capacity) ||
        cost < 0 ||
        capacity <= 0
    ) {
        message.textContent = "Please enter valid route details.";
        message.style.color = "#dc2626";
        return;
    }

    button.disabled = true;

    message.textContent = "Adding route...";
    message.style.color = "#2563eb";

    try {
        const data = await requestData("routes", {
            method: "POST",

            headers: {
                "Content-Type": "application/json"
            },

            body: JSON.stringify({
                source: source,
                destination: destination,
                cost: cost,
                capacity: capacity
            })
        });

        message.textContent =
            data.message || "Route added successfully!";

        message.style.color = "#15803d";

        form.reset();

        await Promise.all([
            loadRoutes(),
            loadSummary()
        ]);

        document.getElementById("optimizationResult").textContent =
            "Network changed. Run optimization again to see updated results.";

    } catch (error) {
        message.textContent = "Error: " + error.message;
        message.style.color = "#dc2626";

    } finally {
        button.disabled = false;
    }
}

// ==========================================
// 9. OPTIMIZE NETWORK
// ==========================================

async function optimizeNetwork() {
    const result = document.getElementById("optimizationResult");
    const button = document.querySelector(".optimize button");

    result.innerHTML = "<p>Optimizing network...</p>";

    if (button) button.disabled = true;

    try {
        const data = await requestData("optimize", {
            method: "POST"
        });

        const totalCost = data.totalCost ?? 0;
        const totalDelivered = data.totalDelivered ?? 0;
        const totalDemand = data.totalDemand ?? 0;
        const unfulfilledDemand = data.unfulfilledDemand ?? 0;

        const routes = data.routes ?? [];

        result.innerHTML = `
            <div class="optimization-stats">

                <div class="result-card">
                    <h3>Total Transportation Cost</h3>
                    <p>₹${totalCost}</p>
                </div>

                <div class="result-card">
                    <h3>Total Delivered</h3>
                    <p>${totalDelivered}</p>
                </div>

                <div class="result-card">
                    <h3>Total Demand</h3>
                    <p>${totalDemand}</p>
                </div>

                <div class="result-card">
                    <h3>Unfulfilled Demand</h3>
                    <p>${unfulfilledDemand}</p>
                </div>

            </div>

            <h3 class="route-heading">
                Route-wise Allocation
            </h3>

            <div class="table-container">

                <table>
                    <thead>
                        <tr>
                            <th>Source</th>
                            <th>Destination</th>
                            <th>Cost</th>
                            <th>Capacity</th>
                            <th>Allocated</th>
                        </tr>
                    </thead>

                    <tbody>
                        ${
                            routes.length === 0
                            ? `<tr>
                                <td colspan="5">
                                    No route allocations found
                                </td>
                               </tr>`

                            : routes.map(route => `
                                <tr>
                                    <td>${route.source}</td>
                                    <td>${route.destination}</td>
                                    <td>₹${route.cost}</td>
                                    <td>${route.capacity}</td>
                                    <td>${route.allocated}</td>
                                </tr>
                            `).join("")
                        }
                    </tbody>
                </table>

            </div>

            <p class="optimization-status ${
                unfulfilledDemand === 0 ? "success" : "warning"
            }">

                ${
                    unfulfilledDemand === 0
                    ? "All demand successfully fulfilled!"
                    : "Some demand could not be fulfilled."
                }

            </p>
        `;

        await loadSummary();

    } catch (error) {
        result.textContent = "Error: " + error.message;

    } finally {
        if (button) button.disabled = false;
    }
}

// ==========================================
// 10. LOAD COMPLETE DASHBOARD
// ==========================================

async function loadDashboard() {
    try {
        if (!await checkServer()) {
            throw new Error("Could not connect to the backend server.");
        }

        await Promise.all([
            loadLocations(),
            loadRoutes(),
            loadSummary()
        ]);

    } catch (error) {
        console.error(error);

        document.getElementById("optimizationResult").textContent =
            `Could not load data: ${error.message}`;
        throw error;
    }
}

// ==========================================
// 11. FACTORY FORM EVENT
// ==========================================

document.getElementById("factoryForm").addEventListener(
    "submit",
    function(event) {
        event.preventDefault();

        addLocation("factories", "factoryForm", {
            name: document.getElementById("factoryName").value.trim(),

            capacity: Number(
                document.getElementById("factoryCapacity").value
            )
        });
    }
);

// ==========================================
// 12. WAREHOUSE FORM EVENT
// ==========================================

document.getElementById("warehouseForm").addEventListener(
    "submit",
    function(event) {
        event.preventDefault();

        addLocation("warehouses", "warehouseForm", {
            name: document.getElementById("warehouseName").value.trim(),

            capacity: Number(
                document.getElementById("warehouseCapacity").value
            )
        });
    }
);

// ==========================================
// 13. RETAIL STORE FORM EVENT
// ==========================================

document.getElementById("storeForm").addEventListener(
    "submit",
    function(event) {
        event.preventDefault();

        addLocation("stores", "storeForm", {
            name: document.getElementById("storeName").value.trim(),

            demand: Number(
                document.getElementById("storeDemand").value
            )
        });
    }
);

// ==========================================
// 14. ROUTE FORM EVENT
// ==========================================

document.getElementById("routeForm").addEventListener(
    "submit",
    addRoute
);

// ==========================================
// 15. START APPLICATION
// ==========================================

loadDashboard().catch(error => {
    console.error(error);
});

document.getElementById("refreshButton").addEventListener("click", async () => {
    const message = document.getElementById("refreshMessage");

    message.textContent = "Refreshing...";
    message.style.color = "#2563eb";

    try {
        await loadDashboard();
        message.textContent = "Dashboard refreshed successfully!";
        message.style.color = "#15803d";
    } catch (error) {
        message.textContent = error.message;
        message.style.color = "#dc2626";
    }
});