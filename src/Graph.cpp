#include "Graph.hpp"

#include <iostream>
#include <queue>
#include <stack>
#include <stdexcept>

using namespace std;

Graph::Graph(int n) : n(n) {
    if (n <= 0) {
        throw invalid_argument("Invalid number of nodes");
    }

    adj.assign(n + 1, {});
    dist.assign(n + 1, oo);
    parent.assign(n + 1, -1);

    // Dummy road for 1-based indexing.
    roads.push_back(Road{});
}

void Graph::rebuildAdj() {
    adj.assign(n + 1, {});

    for (int id = 1; id <= getRoadCount(); ++id) {
        const Road& road = roads[id];
        if (road.isOpen) {
            adj[road.from].emplace_back(road.to, road.travelTime);
            adj[road.to].emplace_back(road.from, road.travelTime);
        }
    }
}

int Graph::addRoad(int u, int v, long long travelTime) {
    if (u < 1 || u > n || v < 1 || v > n) {
        throw out_of_range("Invalid node ID");
    }

    if (u == v) {
        throw invalid_argument("Self-loops are not allowed");
    }

    if (travelTime <= 0) {
        throw invalid_argument("Invalid travel time");
    }

    int id = static_cast<int>(roads.size());

    roads.push_back({id, u, v, travelTime, true});

    adj[u].emplace_back(v, travelTime);
    adj[v].emplace_back(u, travelTime);

    return id;
}

int Graph::getNodeCount() const {
    return n;
}

int Graph::getRoadCount() const {
    return static_cast<int>(roads.size()) - 1;
}

const Road& Graph::getRoad(int roadId) const {
    if (roadId < 1 || roadId > getRoadCount()) {
        throw out_of_range("Invalid road ID");
    }

    return roads[roadId];
}

int Graph::getOtherEndpoint(int roadId, int node) const {
    const Road& road = getRoad(roadId);
    if (road.from == node) {
        return road.to;
    }

    if (road.to == node) {
        return road.from;
    }

    throw invalid_argument("Node is not an endpoint of this road");
}

void Graph::closeRoad(int roadId) {
    getRoad(roadId); // Validate road ID.

    if (roads[roadId].isOpen) {
        roads[roadId].isOpen = false;
        rebuildAdj();
    }
}

void Graph::openRoad(int roadId) {
    getRoad(roadId); // Validate road ID.

    if (!roads[roadId].isOpen) {
        roads[roadId].isOpen = true;
        rebuildAdj();
    }
}

void Graph::updateTravelTime(int roadId, long long travelTime) {
    getRoad(roadId); // Validate road ID.

    if (travelTime <= 0) {
        throw invalid_argument("Invalid travel time");
    }

    roads[roadId].travelTime = travelTime;

    if (roads[roadId].isOpen) {
        rebuildAdj();
    }
}

void Graph::dijkstra(int start) {
    if (start < 1 || start > n) {
        throw out_of_range("Invalid start node");
    }
    dist.assign(n + 1, oo);
    parent.assign(n + 1, -1);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    dist[start] = 0;
    parent[start] = -1;
    pq.emplace(0, start);
    while (!pq.empty()) {
        long long d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) {
            continue;
        }
        for (auto& edge : adj[u]) {
            int v = edge.first;
            long long weight = edge.second;
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.emplace(dist[v], v);
                parent[v] = u;
            }
        }
    }
}

long long Graph::getDistance(int target) const {
    if (target < 1 || target > n) {
        throw out_of_range("Invalid target node");
    }
    return dist[target];
}

vector<int> Graph::getPath(int target) const {
    if (target < 1 || target > n) {
        throw out_of_range("Invalid target node");
    }

    if (dist[target] == oo) {
        return {};
    }
    stack<int> st;
    int cur = target;
    while (~cur) {
        st.push(cur);
        cur = parent[cur];
    }
    vector<int> path;
    while (!st.empty()) {
        path.push_back(st.top());
        st.pop();
    }
    return path;
}

const vector<vector<pair<int, long long>>>& Graph::getAdj() const {
    return adj;
}

const vector<long long>& Graph::getDist() const {
    return dist;
}

const vector<int>& Graph::getParent() const {
    return parent;
}

void Graph::displayGraph() const {
    cout << "\n========== CITY GRAPH ==========\n";

    cout << "Nodes: " << n << '\n';
    cout << "Roads: " << getRoadCount() << '\n';

    cout << "\nAdjacency List (open roads: {neighbor, cost}):\n";
    for (int u = 1; u <= n; ++u) {
        cout << "Location " << u << ":";
        for (const auto& edge : adj[u]) {
            cout << " (" << edge.first << ", " << edge.second << ")";
        }
        cout << '\n';
    }

    cout << "\nAll Roads:\n";
    for (int id = 1; id <= getRoadCount(); ++id) {
        const Road& road = roads[id];
        cout << "  Road " << road.id
             << ": " << road.from << " <-> " << road.to
             << " | Time: " << road.travelTime
             << " min | "
             << (road.isOpen ? "Open" : "Closed")
             << '\n';
    }

    cout << "================================\n";
}