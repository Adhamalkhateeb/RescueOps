#include "Dijkstra.hpp"

#include <algorithm>
#include <queue>

using namespace std;

void dijkstra(
    const vector<vector<pair<int, long long>>>& adj,
    int start,
    int n,
    vector<long long>& dist,
    vector<int>& parent
) {
    dist.assign(n + 1, oo);
    parent.assign(n + 1, -1);

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    dist[start] = 0;
    pq.emplace(0, start);

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.emplace(dist[v], v);
            }
        }
    }
}

vector<int> getPath(int target, const vector<long long>& dist, const vector<int>& parent) {
    vector<int> path;
    if (dist[target] == oo) return path;

    for (int cur = target; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
    }

    reverse(path.begin(), path.end());
    return path;
}