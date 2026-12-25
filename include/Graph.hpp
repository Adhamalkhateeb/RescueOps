#pragma once

#include <vector>
#include "Models.hpp"

using namespace std;

class Graph {
private:
    int n;
    vector<Road> roads;
    vector<vector<int>> adj;

public:
    explicit Graph(int n);

    int addRoad(int u, int v, long long travelTime);

    int getNodeCount() const;

    int getRoadCount() const;

    const Road& getRoad(int roadId) const;

    const vector<int>& getNeighbors(int node) const;

    int getOtherEndpoint(int roadId, int node) const;

    void closeRoad(int roadId);

    void openRoad(int roadId);

    void updateTravelTime(
        int roadId,
        long long travelTime
    );

    void displayGraph() const;
};