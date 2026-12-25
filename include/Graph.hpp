#pragma once

#include <utility>
#include <vector>
#include "Models.hpp"

using namespace std;

class Graph {
public:
    static constexpr long long oo = 1'000'000'000'000'000'000LL;

private:
    int n;
    vector<Road> roads;
    vector<vector<pair<int, long long>>> adj;
    vector<long long> dist;
    vector<int> parent;

    void rebuildAdj();

public:
    explicit Graph(int n);

    int addRoad(int u, int v, long long travelTime);
    int getNodeCount() const;
    int getRoadCount() const;
    const Road& getRoad(int roadId) const;
    int getOtherEndpoint(int roadId, int node) const;

    void closeRoad(int roadId);
    void openRoad(int roadId);
    void updateTravelTime(int roadId, long long travelTime);

    void dijkstra(int start);
    long long getDistance(int target) const;
    vector<int> getPath(int target) const;

    const vector<vector<pair<int, long long>>>& getAdj() const;
    const vector<long long>& getDist() const;
    const vector<int>& getParent() const;

    void displayGraph() const;
};