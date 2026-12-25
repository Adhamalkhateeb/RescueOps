#include "Graph.hpp"
#include "Scenario.hpp"

#include <iostream>

using namespace std;

static void printShortestPath(Graph& graph, int start, int target) {
    graph.dijkstra(start);

    if (graph.getDistance(target) == Graph::oo) {
        cout << "Path " << start << " -> " << target << ": -1\n";
        return;
    }

    cout << "Path " << start << " -> " << target
         << " (cost " << graph.getDistance(target) << "): ";
    for (int node : graph.getPath(target)) {
        cout << node << ' ';
    }
    cout << '\n';
}

int main() {
    Graph graph(4);

    graph.addRoad(1, 2, 4);
    graph.addRoad(2, 3, 1);
    graph.addRoad(3, 4, 4);
    graph.addRoad(2, 4, 10);

    graph.displayGraph();
    printShortestPath(graph, 1, 4);

    graph.closeRoad(3);
    graph.displayGraph();
    printShortestPath(graph, 1, 4);

    graph.updateTravelTime(4, 7);
    graph.displayGraph();
    printShortestPath(graph, 1, 4);

    return 0;
}