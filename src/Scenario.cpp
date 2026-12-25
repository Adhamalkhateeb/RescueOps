#include "Scenario.hpp"

#include <stdexcept>
#include <string>

using namespace std;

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

    // 2. Load roads.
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

    // 3. Load ambulances.
    for (int i = 0; i < k; ++i) {

        int id, location;

        if (!(input >> id >> location)) {
            throw runtime_error("Invalid ambulance data");
        }

        if (id <= 0 || location < 1 || location > n) {
            throw invalid_argument("Invalid ambulance ID or location");
        }

        if (scenario.ambulances.count(id)) {
            throw invalid_argument("Duplicate ambulance ID");
        }

        scenario.ambulances.emplace(
            id,
            Ambulance{id, location, true, -1}
        );
    }

    // 4. Load incidents.
    for (int i = 0; i < r; ++i) {

        int id, location;

        if (!(input >> id >> location)) {
            throw runtime_error("Invalid incident data");
        }

        if (id <= 0 || location < 1 || location > n) {
            throw invalid_argument("Invalid incident ID or location");
        }

        if (scenario.incidents.count(id)) {
            throw invalid_argument("Duplicate incident ID");
        }

        scenario.incidents.emplace(
            id,
            Incident{
                id,
                location,
                IncidentStatus::Pending,
                -1
            }
        );
    }

    // 5. Read the number of event commands.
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

    // 6. Load event commands without executing them.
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