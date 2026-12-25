#include "Graph.hpp"

int main() {
    Graph graph(4);

    graph.addRoad(1, 2, 4);
    graph.addRoad(2, 3, 1);
    graph.addRoad(3, 4, 4);
    graph.addRoad(2, 4, 10);

    graph.displayGraph();

    graph.closeRoad(3);
    graph.displayGraph();

    graph.updateTravelTime(4, 7);
    graph.displayGraph();

    return 0;
}