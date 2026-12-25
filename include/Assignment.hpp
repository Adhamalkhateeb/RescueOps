#pragma once

#include <utility>
#include <vector>

using namespace std;

struct DPResult {
    int coverage = 0;
    long long worstETA = 0;
    vector<pair<int, int>> matched; // {ambulanceIdx, incidentIdx}
};

DPResult solveBitmaskDP(const vector<vector<long long>>& distMat);
