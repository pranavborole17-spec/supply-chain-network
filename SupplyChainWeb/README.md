# Supply Chain Web App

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
