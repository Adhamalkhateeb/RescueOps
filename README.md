# RescueOps

RescueOps is a C++20 command-line simulator for ambulance dispatch. It matches available ambulances to as many reachable incidents as possible. Among plans that cover the same number of incidents, it chooses one with the shortest worst arrival time. Each assignment includes the route and estimated travel time in minutes.

## Engineering approach

The planner treats dispatch as a two-stage optimization problem, rather than a nearest-ambulance greedy heuristic.

1. Model the city as an undirected weighted adjacency list; closed roads are excluded.
2. Run Dijkstra from each distinct available ambulance location to build the ambulance-to-incident travel-time matrix. Reuse shortest-path trees for ambulances sharing a location within a plan.
3. Use bitmask dynamic programming over incident subsets: maximize the number of reachable assignments, then minimize the maximum ETA among them. Each ambulance and incident can appear in at most one assignment.
4. Reconstruct assignments and routes from the DP choices and shortest-path parent arrays.

For N locations, M roads, A available ambulances, S distinct ambulance locations, and P pending incidents, the planning core uses O(S(N + M) log(N + M) + AP·2^P) time (excluding sorting and output) and O(SN + A·2^P + AP + N + M) space. The exponential assignment stage is deliberately bounded to P ≤ 15 in scenario files. Road updates rebuild the open-road adjacency list; the next plan recalculates routes.

### Project structure

- [Graph.cpp](src/Graph.cpp): weighted network and road state updates.
- [Dijkstra.cpp](src/Dijkstra.cpp): shortest-path search and route reconstruction.
- [Assignment.cpp](src/Assignment.cpp): exact subset DP and assignment reconstruction.
- [Dispatcher.cpp](src/Dispatcher.cpp): planning, dispatch state transitions and command validation.
- [Scenario.cpp](src/Scenario.cpp): scenario loading and input validation.

**Scope:** an educational simulation, not a production emergency-services system. Travel times are fixed within a single plan; no GPS or live traffic feed is connected.

## Build and run

From the repository root on Windows, use CMake 3.20 or newer with MinGW-w64. Make sure `g++` and `mingw32-make` are on your PATH.

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_CXX_COMPILER=g++
cmake --build build
.\build\rescueops.exe data/sample.txt
```

The [sample scenario](data/sample.txt) starts with two ambulances and two incidents. Its first `PLAN` prints `PLAN 2 5`, meaning both incidents can be served and the slower ambulance arrives in five minutes. The scenario then closes road 3 and requests another plan so you can see how the closure affects the routes.

For interactive mode, run `.\build\rescueops.exe` without arguments. Choose **1** to explore the sample city, **2** to execute its commands before entering the menu, or **3** to enter your own road network.

## Scenario files

Pass a text file as the first argument to run its commands in order. Use the following line order.

| Lines | Contents |
| --- | --- |
| Header | `N M K R` — counts of locations, roads, ambulances, and incidents |
| Next M | `from to minutes` — a two-way road between distinct locations |
| Next K | `ambulance_id location` — an available ambulance |
| Next R | `incident_id location` — a pending incident |
| Next line | `Q` — number of commands |
| Next Q | One command per line |

Locations are numbered from 1 to N. Roads are numbered from 1 in input order. Ambulance and incident IDs must be positive and unique within their respective groups. A scenario file supports up to 20,000 locations, 50,000 roads, 15 ambulances, 15 initial incidents, and 100 commands. Road times are whole minutes from 1 through 1,000,000,000.

## Commands

| Command | Effect |
| --- | --- |
| `PLAN` | Preview assignments for available ambulances and pending incidents. |
| `DISPATCH` | Compute and commit the current plan, marking its ambulances busy and incidents assigned. |
| `COMPLETE ambulance_id location` | Complete the busy ambulance's incident and make it available at the supplied location. |
| `STATUS` | Print counts in order of available ambulances, busy ambulances, pending incidents, assigned incidents, completed incidents, and cancelled incidents. |
| `ADD_INCIDENT id location` | Add an incident. Up to 15 incidents may be pending at once. |
| `CANCEL_INCIDENT id` | Cancel a pending incident. |
| `ADD_AMBULANCE id location` | Add an available ambulance, up to 15 total. |
| `UPDATE_LOCATION ambulance_id location` | Move an available ambulance. |
| `CLOSE_ROAD road_id` / `OPEN_ROAD road_id` | Close or reopen a road for subsequent plans. |
| `UPDATE_TRAFFIC road_id minutes` | Change travel time while preserving the road's open or closed state. |

In file mode, each `PLAN` or `DISPATCH` header gives the assignment count and worst ETA. Each following assignment row contains the incident ID, ambulance ID, ETA, number of locations on the route, and those locations in travel order.
