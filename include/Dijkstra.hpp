#pragma once

#include <utility>
#include <vector>

using namespace std;

constexpr long long oo = 1e18;

void dijkstra(
    const vector<vector<pair<int, long long>>>& adj,
    int start,
    int n,
    vector<long long>& dist,
    vector<int>& parent
);

vector<int> getPath(int target, const vector<long long>& dist, const vector<int>& parent);
