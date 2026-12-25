#include "Assignment.hpp"
#include "Dijkstra.hpp"

#include <algorithm>
#include <bit>

using namespace std;
#define BitCount __builtin_popcount

using Matrix = vector<vector<long long>>;


static long long solve(int a, int mask, const Matrix &dist, Matrix &memo, vector<vector<int> > &choice) {
    if (mask == 0) return 0;
    if (a == 0) return oo;

    long long& res = memo[a][mask];
    if (res != -1) return res;

    //skip the current ambulance.
    res = solve(a - 1, mask, dist, memo, choice);

    //assign one incident from the mask to it.
    for (int i = dist[0].size() - 1; i >= 0; --i) {
        if (!(mask & (1 << i))) continue;

        long long rest = solve(a - 1, mask ^ (1 << i), dist, memo, choice);
        long long worst = max(rest, dist[a - 1][i]);

        if (worst < res) {
            res = worst;
            choice[a][mask] = i;
        }
    }
    return res;
}

DPResult solveBitmaskDP(const Matrix& dist) {
    if (dist.empty() || dist[0].empty()) return {};

    int A = dist.size();
    int total = 1 << dist[0].size();

    Matrix memo(A + 1, vector<long long>(total, -1));
    vector<vector<int>> choice(A + 1, vector<int>(total, -1));

    DPResult result;
    int bestMask = 0;


    for (int mask = 1; mask < total; ++mask) {
        long long worst = solve(A, mask, dist, memo, choice);
        if (worst == oo) continue;

        int covered = BitCount(mask);
        if (covered > result.coverage ||
            (covered == result.coverage && worst < result.worstETA)) {
            result.coverage = covered;
            result.worstETA = worst;
            bestMask = mask;
        }
    }

    // Walk back through the choice
    for (int a = A, mask = bestMask; mask != 0; --a) {
        int i = choice[a][mask];
        if (i == -1) continue;  // this ambulance was skipped

        result.matched.emplace_back(a - 1, i);
        mask ^= 1 << i;
    }

    reverse(result.matched.begin(), result.matched.end());
    return result;
}