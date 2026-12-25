#include "Scenario.hpp"

#include <stdexcept>
#include <string>

using namespace std;

template <class Item>
static void loadItems(istream& input, int count, int n,
                      unordered_map<int, Item>& items, const string& kind) {
    for (int i = 0; i < count; ++i) {
        Item item;

        if (!(input >> item.id >> item.location)) {
            throw runtime_error("Invalid " + kind + " data");
        }

        if (item.id <= 0 || item.location < 1 || item.location > n) {
            throw invalid_argument("Invalid " + kind + " ID or location");
        }

        if (!items.emplace(item.id, item).second) {
            throw invalid_argument("Duplicate " + kind + " ID");
        }
    }
}

Scenario loadScenario(istream& input) {
    int n, m, k, r;

    if (!(input >> n >> m >> k >> r)) {
        throw runtime_error("Invalid scenario header");
    }
    if (n < 1 || n > 20000 ||
        m < 0 || m > 50000 ||
        k < 0 || k > 15 ||
        r < 0 || r > 15) {
        throw invalid_argument("Invalid scenario dimensions");
    }

    Scenario scenario(n);

    // Load roads
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long travelTime;

        if (!(input >> u >> v >> travelTime)) {
            throw runtime_error("Invalid road data");
        }

        if (travelTime <= 0 || travelTime > 1000000000LL) {
            throw invalid_argument("Invalid travel time");
        }

        scenario.graph.addRoad(u, v, travelTime);
    }

    //Load ambulances and incidents.
    loadItems(input, k, n, scenario.ambulances, "ambulance");
    loadItems(input, r, n, scenario.incidents, "incident");

    // Read the number of event commands.
    int q;
    if (!(input >> q) || q < 0 || q > 100) {
        throw invalid_argument("Invalid number of commands");
    }

    string line;

    // Consume and validate the remainder of the Q line.
    getline(input, line);

    if (line.find_first_not_of(" \t\r") != string::npos) {
        throw invalid_argument("Unexpected data after query count");
    }

    // Load event commands without executing them.
    for (int i = 0; i < q; ++i) {
        if (!getline(input, line)) {
            throw runtime_error("Missing event command");
        }

        if (line.find_first_not_of(" \t\r") == string::npos) {
            throw invalid_argument("Empty event command");
        }

        scenario.commands.push_back(line);
    }

    return scenario;
}