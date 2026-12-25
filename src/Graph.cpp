#include "Graph.hpp"

#include <stdexcept>

using namespace std;

Graph::Graph(int n) : n(n) {
    if (n <= 0) throw invalid_argument("Invalid number of nodes");
    adj.assign(n + 1, {});
    roads.push_back(Road{});  // 1-based indexing
}

void Graph::addRoad(int u, int v, long long travelTime) {
    if (u < 1 || u > n || v < 1 || v > n) throw out_of_range("Invalid node ID");
    if (u == v || travelTime <= 0) throw invalid_argument("Invalid road");

    roads.push_back({u, v, travelTime, true});
    adj[u].emplace_back(v, travelTime);
    adj[v].emplace_back(u, travelTime);
}

Road& Graph::roadAt(int roadId) {
    if (roadId < 1 || roadId > getRoadCount()) throw out_of_range("Invalid road ID");
    return roads[roadId];
}

void Graph::rebuildAdj() {
    adj.assign(n + 1, {});

    for (const Road& road : roads) {
        if (road.from == 0 || !road.isOpen) continue;  // skip dummy and closed

        adj[road.from].emplace_back(road.to, road.travelTime);
        adj[road.to].emplace_back(road.from, road.travelTime);
    }
}

void Graph::setOpen(int roadId, bool open) {
    Road& road = roadAt(roadId);
    if (road.isOpen == open) return;

    road.isOpen = open;
    rebuildAdj();
}

void Graph::closeRoad(int roadId) { setOpen(roadId, false); }
void Graph::openRoad(int roadId) { setOpen(roadId, true); }

void Graph::updateTravelTime(int roadId, long long travelTime) {
    Road& road = roadAt(roadId);
    if (travelTime <= 0) throw invalid_argument("Invalid travel time");

    road.travelTime = travelTime;
    if (road.isOpen) rebuildAdj();
}

int Graph::getNodeCount() const { return n; }
int Graph::getRoadCount() const { return static_cast<int>(roads.size()) - 1; }
const vector<vector<pair<int, long long>>>& Graph::getAdj() const { return adj; }