#include "Dispatcher.hpp"
#include "Assignment.hpp"
#include "Dijkstra.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <unordered_map>

using namespace std;

static constexpr int MAX_ENTITIES = 15;
static constexpr long long MAX_TIME = 1e9;

static bool validNode(const Scenario& sc, int node) {
    return node >= 1 && node <= sc.graph.getNodeCount();
}

static bool validRoad(const Scenario& sc, int roadId) {
    return roadId >= 1 && roadId <= sc.graph.getRoadCount();
}

template <class... Args>
static bool readArgs(istringstream& iss, Args&... args) {
    string extra;
    return (iss >> ... >> args) && !(iss >> extra);
}

template <class Map, class Pred>
static auto filterSorted(const Map& items, Pred keep) {
    vector<typename Map::mapped_type> result;

    for (auto& [id, item] : items) {
        if (keep(item)) {
            result.push_back(item);
        }
    }

    sort(result.begin(), result.end(), [](auto& a, auto& b) {
        return a.id < b.id;
    });
    return result;
}

PlanResult buildPlan(const Scenario& sc) {
    auto ambulances = filterSorted(sc.ambulances, [](auto& a) {
        return a.isAvailable;
    });

    auto incidents = filterSorted(sc.incidents, [](auto& i) {
        return i.status == IncidentStatus::Pending;
    });
    int A = ambulances.size();
    int P = incidents.size();

    if (A == 0 || P == 0) {
        return {};
    }
    struct Tree {
        vector<long long> dist;
        vector<int> parent;
    };
    unordered_map<int, Tree> trees;
    vector<vector<long long>> distMat(A, vector<long long>(P));

    for (int a = 0; a < A; ++a) {
        int source = ambulances[a].location;

        auto [it, isNew] = trees.try_emplace(source);
        Tree& tree = it->second;

        if (isNew) {
            dijkstra(sc.graph.getAdj(), source, sc.graph.getNodeCount(), tree.dist, tree.parent);
        }

        for (int i = 0; i < P; ++i) {
            distMat[a][i] = tree.dist[incidents[i].location];
        }
    }
    DPResult dp = solveBitmaskDP(distMat);
    PlanResult plan{dp.coverage, dp.worstETA, {}};
    for (auto [a, i] : dp.matched) {
        Tree& tree = trees[ambulances[a].location];

        plan.pairs.push_back({
            incidents[i].id,
            ambulances[a].id,
            distMat[a][i],
            getPath(incidents[i].location, tree.dist, tree.parent)
        });
    }
    sort(plan.pairs.begin(), plan.pairs.end(), [](auto& x, auto& y) {
        return x.incidentId < y.incidentId;
    });

    return plan;
}

static void printPlan(const string& label, const PlanResult& plan) {
    cout << label << ' ' << plan.coverage << ' ' << plan.worstETA << '\n';
    for (auto& p : plan.pairs) {
        cout << p.incidentId << ' '
             << p.ambulanceId << ' '
             << p.eta << ' '
             << p.path.size();

        for (int node : p.path) {
            cout << ' ' << node;
        }

        cout << '\n';
    }
}

static void printStatus(const Scenario& sc) {
    int available = 0, busy = 0;

    for (auto& [id, amb] : sc.ambulances) {
        (amb.isAvailable ? available : busy)++;
    }

    int pending = 0, assigned = 0, completed = 0, cancelled = 0;

    for (auto& [id, inc] : sc.incidents) {
        if (inc.status == IncidentStatus::Pending) pending++;
        else if (inc.status == IncidentStatus::Assigned) assigned++;
        else if (inc.status == IncidentStatus::Completed) completed++;
        else cancelled++;
    }
    cout << "STATUS " << available << ' ' << busy << ' ' << pending << ' ' << assigned << ' ' << completed << ' ' << cancelled << '\n';
}


void dispatch(Scenario& sc, const PlanResult& plan) {
    for (auto& p : plan.pairs) {
        auto& amb = sc.ambulances[p.ambulanceId];
        auto& inc = sc.incidents[p.incidentId];

        amb.isAvailable = false;
        amb.assignedIncidentId = p.incidentId;

        inc.status = IncidentStatus::Assigned;
        inc.assignedAmbulanceId = p.ambulanceId;
    }
}

static bool addIncident(Scenario& sc, istringstream& args) {
    int id, loc;

    if (!readArgs(args, id, loc)) return false;
    if (id <= 0 || !validNode(sc, loc)) return false;
    if (sc.incidents.count(id)) return false;

    auto pending = count_if(sc.incidents.begin(), sc.incidents.end(), [](auto& entry) {
        return entry.second.status == IncidentStatus::Pending;
    });

    if (pending >= MAX_ENTITIES) return false;

    sc.incidents[id] = {id, loc, IncidentStatus::Pending, -1};
    return true;
}

static bool cancelIncident(Scenario& sc, istringstream& args) {
    int id;

    if (!readArgs(args, id)) return false;
    if (!sc.incidents.count(id)) return false;
    if (sc.incidents[id].status != IncidentStatus::Pending) return false;

    sc.incidents[id].status = IncidentStatus::Cancelled;
    return true;
}

static bool addAmbulance(Scenario& sc, istringstream& args) {
    int id, loc;

    if (!readArgs(args, id, loc)) return false;
    if (id <= 0 || !validNode(sc, loc)) return false;
    if (sc.ambulances.count(id)) return false;
    if (static_cast<int>(sc.ambulances.size()) >= MAX_ENTITIES) return false;

    sc.ambulances[id] = {id, loc, true, -1};
    return true;
}

static bool updateLocation(Scenario& sc, istringstream& args) {
    int id, loc;

    if (!readArgs(args, id, loc)) return false;
    if (!sc.ambulances.count(id) || !validNode(sc, loc)) return false;
    if (!sc.ambulances[id].isAvailable) return false;

    sc.ambulances[id].location = loc;
    return true;
}

static bool setRoad(Scenario& sc, istringstream& args, bool close) {
    int road;

    if (!readArgs(args, road) || !validRoad(sc, road)) return false;

    if (close) sc.graph.closeRoad(road);
    else       sc.graph.openRoad(road);

    return true;
}

static bool updateTraffic(Scenario& sc, istringstream& args) {
    int road;
    long long time;

    if (!readArgs(args, road, time)) return false;
    if (!validRoad(sc, road)) return false;
    if (time <= 0 || time > MAX_TIME) return false;

    sc.graph.updateTravelTime(road, time);
    return true;
}

static bool complete(Scenario& sc, istringstream& args) {
    int id, loc;

    if (!readArgs(args, id, loc)) return false;
    if (!sc.ambulances.count(id) || !validNode(sc, loc)) return false;
    if (sc.ambulances[id].isAvailable) return false;

    auto& amb = sc.ambulances[id];
    sc.incidents[amb.assignedIncidentId].status = IncidentStatus::Completed;

    amb.isAvailable = true;
    amb.assignedIncidentId = -1;
    amb.location = loc;
    return true;
}

bool applyCommand(Scenario& sc, const string& line) {
    istringstream args(line);
    string cmd;
    args >> cmd;

    if (cmd == "ADD_INCIDENT")    return addIncident(sc, args);
    if (cmd == "CANCEL_INCIDENT") return cancelIncident(sc, args);
    if (cmd == "ADD_AMBULANCE")   return addAmbulance(sc, args);
    if (cmd == "UPDATE_LOCATION") return updateLocation(sc, args);
    if (cmd == "CLOSE_ROAD")      return setRoad(sc, args, true);
    if (cmd == "OPEN_ROAD")       return setRoad(sc, args, false);
    if (cmd == "UPDATE_TRAFFIC")  return updateTraffic(sc, args);
    if (cmd == "COMPLETE")        return complete(sc, args);
    return false;
}

void executeCommand(Scenario& sc, const string& line) {
    istringstream args(line);
    string cmd;
    args >> cmd;

    // Commands that print their own output.
    if (cmd == "PLAN" || cmd == "DISPATCH") {
        if (!readArgs(args)) {
            cout << "ERROR\n";
            return;
        }

        PlanResult plan = buildPlan(sc);

        if (cmd == "DISPATCH") {
            dispatch(sc, plan);
        }

        printPlan(cmd, plan);
        return;
    }

    if (cmd == "STATUS") {
        if (!readArgs(args)) {
            cout << "ERROR\n";
            return;
        }
        printStatus(sc);
        return;
    }

    cout << (applyCommand(sc, line) ? "OK\n" : "ERROR\n");
}