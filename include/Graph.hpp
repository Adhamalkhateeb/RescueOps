#pragma once

#include "Models.hpp"

#include <utility>
#include <vector>

using namespace std;

class Graph {
private:
    int n;
    vector<Road> roads;
    vector<vector<pair<int, long long>>> adj;

    Road& roadAt(int roadId);
    void setOpen(int roadId, bool open);
    void rebuildAdj();

public:
    explicit Graph(int n);

    void addRoad(int u, int v, long long travelTime);
    void closeRoad(int roadId);
    void openRoad(int roadId);
    void updateTravelTime(int roadId, long long travelTime);

    int getNodeCount() const;
    int getRoadCount() const;
    const vector<vector<pair<int, long long>>>& getAdj() const;
};