#include "Dispatcher.hpp"
#include "Scenario.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

static bool openSampleFile(ifstream& file) {
    file.open("data/sample.txt");
    if (!file) file.open("../data/sample.txt");
    return file.is_open();
}

static void clearBadInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static const char* statusName(IncidentStatus s) {
    if (s == IncidentStatus::Pending) return "Pending";
    if (s == IncidentStatus::Assigned) return "Assigned";
    if (s == IncidentStatus::Completed) return "Completed";
    return "Cancelled";
}

static void printGraph(const Graph& graph) {
    const auto& adj = graph.getAdj();
    cout << "\n=== City Graph (open roads) ===\n"
         << "Locations: " << graph.getNodeCount()
         << " | Roads: " << graph.getRoadCount() << '\n';
    for (int u = 1; u <= graph.getNodeCount(); ++u) {
        cout << "  Location " << u << ":";
        if (adj[u].empty()) {
            cout << " (no open roads)";
        } else {
            for (auto [v, w] : adj[u]) {
                cout << " -> " << v << " (" << w << " min)";
            }
        }
        cout << '\n';
    }
}

static void printPlanFriendly(const PlanResult& plan, bool committed) {
    cout << (committed ? "\n=== Dispatch Committed ===\n"
                       : "\n=== Best Plan (Read-only, nothing assigned yet) ===\n");
    if (plan.coverage == 0) {
        cout << "No feasible assignments right now (no available ambulance can reach a pending incident).\n";
        return;
    }

    cout << "Assigned: " << plan.coverage << " incident(s) | Worst ETA: " << plan.worstETA << " min\n";
    for (const auto& p : plan.pairs) {
        cout << "  - Incident #" << p.incidentId
             << " <- Ambulance #" << p.ambulanceId
             << " | ETA: " << p.eta << " min"
             << " | Route: ";
        for (size_t i = 0; i < p.path.size(); ++i) {
            if (i) cout << " -> ";
            cout << p.path[i];
        }
        cout << '\n';
    }
}

static void printStatusFriendly(const Scenario& sc) {
    int avail = 0, busy = 0, pend = 0, assigned = 0, done = 0, cancelled = 0;

    vector<Ambulance> ambs;
    for (const auto& [id, a] : sc.ambulances) {
        (a.isAvailable ? avail : busy)++;
        ambs.push_back(a);
    }
    sort(ambs.begin(), ambs.end(), [](const auto& a, const auto& b) { return a.id < b.id; });

    vector<Incident> incs;
    for (const auto& [id, inc] : sc.incidents) {
        if (inc.status == IncidentStatus::Pending) pend++;
        else if (inc.status == IncidentStatus::Assigned) assigned++;
        else if (inc.status == IncidentStatus::Completed) done++;
        else cancelled++;
        incs.push_back(inc);
    }
    sort(incs.begin(), incs.end(), [](const auto& a, const auto& b) { return a.id < b.id; });

    cout << "\n=== Current Status ===\n"
         << "Ambulances: " << avail << " available, " << busy << " busy\n";
    for (const auto& a : ambs) {
        cout << "  - Ambulance #" << a.id << " @ location " << a.location << " | ";
        if (a.isAvailable) cout << "Available\n";
        else cout << "Busy (Incident #" << a.assignedIncidentId << ")\n";
    }

    cout << "Incidents : " << pend << " pending, " << assigned << " assigned, "
         << done << " completed, " << cancelled << " cancelled\n";
    for (const auto& inc : incs) {
        cout << "  - Incident #" << inc.id << " @ location " << inc.location
             << " | " << statusName(inc.status);
        if (inc.status == IncidentStatus::Assigned) {
            cout << " (Ambulance #" << inc.assignedAmbulanceId << ")";
        }
        cout << '\n';
    }
}

static bool runAction(Scenario& sc, const string& cmd, const string& okMsg, const string& errMsg) {
    if (applyCommand(sc, cmd)) {
        cout << "[OK] " << okMsg << '\n';
        return true;
    }
    cout << "[ERROR] " << errMsg << '\n';
    return false;
}

static void runMenu(Scenario& sc) {
    while (true) {
        cout << "\n--- RescueOps Menu ---\n"
             << "1. Plan (show best assignment)\n"
             << "2. Dispatch (commit assignment)\n"
             << "3. Add incident\n"
             << "4. Cancel incident\n"
             << "5. Add ambulance\n"
             << "6. Update ambulance location\n"
             << "7. Close road\n"
             << "8. Open road\n"
             << "9. Update traffic\n"
             << "10. Complete incident\n"
             << "11. Status\n"
             << "12. Show graph\n"
             << "0. Exit\n"
             << "Choose: ";

        int choice;
        if (!(cin >> choice)) {
            if (cin.eof()) return;
            clearBadInput();
            cout << "[ERROR] Please enter a number from the menu.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Goodbye!\n";
            return;
        }

        if (choice == 1) {
            printPlanFriendly(buildPlan(sc), false);
        } else if (choice == 2) {
            PlanResult plan = buildPlan(sc);
            dispatch(sc, plan);
            printPlanFriendly(plan, true);
        } else if (choice == 3) {
            int id, loc;
            cout << "Enter incident id and location: ";
            if (!(cin >> id >> loc)) { clearBadInput(); cout << "[ERROR] Enter two integers.\n"; continue; }
            runAction(
                sc,
                "ADD_INCIDENT " + to_string(id) + " " + to_string(loc),
                "Incident #" + to_string(id) + " added at location " + to_string(loc) + ".",
                "Could not add incident (check ID > 0, unique ID, valid location, max 15 pending)."
            );
        } else if (choice == 4) {
            int id;
            cout << "Enter incident id: ";
            if (!(cin >> id)) { clearBadInput(); cout << "[ERROR] Enter an integer ID.\n"; continue; }
            runAction(
                sc,
                "CANCEL_INCIDENT " + to_string(id),
                "Incident #" + to_string(id) + " cancelled.",
                "Could not cancel incident (must exist and be Pending)."
            );
        } else if (choice == 5) {
            int id, loc;
            cout << "Enter ambulance id and location: ";
            if (!(cin >> id >> loc)) { clearBadInput(); cout << "[ERROR] Enter two integers.\n"; continue; }
            runAction(
                sc,
                "ADD_AMBULANCE " + to_string(id) + " " + to_string(loc),
                "Ambulance #" + to_string(id) + " added at location " + to_string(loc) + ".",
                "Could not add ambulance (check ID > 0, unique ID, valid location, max 15 ambulances)."
            );
        } else if (choice == 6) {
            int id, loc;
            cout << "Enter ambulance id and new location: ";
            if (!(cin >> id >> loc)) { clearBadInput(); cout << "[ERROR] Enter two integers.\n"; continue; }
            runAction(
                sc,
                "UPDATE_LOCATION " + to_string(id) + " " + to_string(loc),
                "Ambulance #" + to_string(id) + " moved to location " + to_string(loc) + ".",
                "Could not move ambulance (must exist, be Available, and location must be valid)."
            );
        } else if (choice == 7) {
            int roadId;
            cout << "Enter road id: ";
            if (!(cin >> roadId)) { clearBadInput(); cout << "[ERROR] Enter an integer road ID.\n"; continue; }
            runAction(
                sc,
                "CLOSE_ROAD " + to_string(roadId),
                "Road #" + to_string(roadId) + " is now closed.",
                "Invalid road ID (must be between 1 and " + to_string(sc.graph.getRoadCount()) + ")."
            );
        } else if (choice == 8) {
            int roadId;
            cout << "Enter road id: ";
            if (!(cin >> roadId)) { clearBadInput(); cout << "[ERROR] Enter an integer road ID.\n"; continue; }
            runAction(
                sc,
                "OPEN_ROAD " + to_string(roadId),
                "Road #" + to_string(roadId) + " is now open.",
                "Invalid road ID (must be between 1 and " + to_string(sc.graph.getRoadCount()) + ")."
            );
        } else if (choice == 9) {
            int roadId;
            long long newTime;
            cout << "Enter road id and new travel time: ";
            if (!(cin >> roadId >> newTime)) { clearBadInput(); cout << "[ERROR] Enter road ID and travel time.\n"; continue; }
            runAction(
                sc,
                "UPDATE_TRAFFIC " + to_string(roadId) + " " + to_string(newTime),
                "Road #" + to_string(roadId) + " travel time updated to " + to_string(newTime) + " min (closed roads stay closed).",
                "Could not update traffic (check road ID and 1 <= time <= 1000000000)."
            );
        } else if (choice == 10) {
            int ambId, loc;
            cout << "Enter ambulance id and new location: ";
            if (!(cin >> ambId >> loc)) { clearBadInput(); cout << "[ERROR] Enter two integers.\n"; continue; }
            runAction(
                sc,
                "COMPLETE " + to_string(ambId) + " " + to_string(loc),
                "Ambulance #" + to_string(ambId) + " completed its incident and is now available at location " + to_string(loc) + ".",
                "Could not complete incident (ambulance must exist, be Busy, and location must be valid)."
            );
        } else if (choice == 11) {
            printStatusFriendly(sc);
        } else if (choice == 12) {
            printGraph(sc.graph);
        } else {
            cout << "[ERROR] Invalid choice. Pick a number from 0 to 12.\n";
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        try {
            ifstream file(argv[1]);
            if (!file) { cerr << "Cannot open " << argv[1] << '\n'; return 1; }
            Scenario sc = loadScenario(file);
            for (const string& cmd : sc.commands) {
                executeCommand(sc, cmd);
            }
            return 0;
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << '\n';
            return 1;
        }
    }

    while (true) {
        cout << "\n=== RescueOps ===\n"
             << "1. Load sample city (ready for menu)\n"
             << "2. Load & run sample.txt automatically\n"
             << "3. Enter custom graph (N M, then M roads)\n"
             << "0. Exit\n"
             << "Choose: ";

        int startChoice;
        if (!(cin >> startChoice)) {
            if (cin.eof()) return 0;
            clearBadInput();
            cout << "[ERROR] Please enter a number from the menu.\n";
            continue;
        }

        if (startChoice == 0) {
            cout << "Goodbye!\n";
            return 0;
        }

        try {
            if (startChoice == 1 || startChoice == 2) {
                ifstream file;
                if (!openSampleFile(file)) {
                    cout << "[ERROR] Cannot open data/sample.txt\n";
                    continue;
                }
                Scenario sc = loadScenario(file);
                if (startChoice == 2) {
                    cout << "\n=== Running sample.txt ===\n";
                    for (const string& cmd : sc.commands) {
                        cout << "> " << cmd << '\n';
                        executeCommand(sc, cmd);
                    }
                    printStatusFriendly(sc);
                } else {
                    cout << "\n[OK] Sample city loaded (ready to use from the menu).\n";
                    printGraph(sc.graph);
                    printStatusFriendly(sc);
                }
                runMenu(sc);
                return 0;
            }

            if (startChoice == 3) {
                int n, m;
                cout << "Enter N (locations) and M (roads): ";
                if (!(cin >> n >> m) || n <= 0 || m < 0) {
                    clearBadInput();
                    cout << "[ERROR] Invalid N or M.\n";
                    continue;
                }
                Scenario sc(n);
                for (int i = 0; i < m; ++i) {
                    int u, v;
                    long long w;
                    cout << "Road " << (i + 1) << " (u v time): ";
                    if (!(cin >> u >> v >> w)) {
                        throw runtime_error("Invalid road input");
                    }
                    sc.graph.addRoad(u, v, w);
                }
                cout << "\n[OK] Graph created. Now add ambulances and incidents from the menu.\n";
                printGraph(sc.graph);
                runMenu(sc);
                return 0;
            }

            cout << "[ERROR] Invalid choice. Pick a number from 0 to 3.\n";
        } catch (const exception& e) {
            clearBadInput();
            cout << "[ERROR] " << e.what() << '\n';
        }
    }
}
