#include "Graph.hpp"
#include <iostream>
#include <stdexcept>


Graph::Graph(int n) {

}

// Add a bidirectional road and return its ID.
int Graph::addRoad(int u, int v, long long travelTime) {
    // TODO:
    // Validate both endpoints and travel time.
    // Reject self-loops.
    // Generate a unique road ID.
    // Store the road once.
    // Add the road ID to both adjacency lists.

    throw std::logic_error("Not implemented");
}

int Graph::getNodeCount() const {
    // TODO: Return number of nodes.
    throw std::logic_error("Not implemented");
}

int Graph::getRoadCount() const {
    // TODO: Return number of roads, excluding the dummy road.
    throw std::logic_error("Not implemented");
}

const Road& Graph::getRoad(int roadId) const {
    // TODO:
    // Validate roadId.
    // Return the corresponding road.

    throw std::logic_error("Not implemented");
}

const std::vector<int>& Graph::getNeighbors(int node) const {
    // TODO:
    // Validate node.
    // Return its adjacency list.

    throw std::logic_error("Not implemented");
}

int Graph::getOtherEndpoint(int roadId, int node) const {
    // TODO:
    // Retrieve the road.
    // If node is one endpoint, return the other.
    // Otherwise, throw an exception.

    throw std::logic_error("Not implemented");
}

void Graph::closeRoad(int roadId) {
    // TODO:
    // Validate roadId.
    // Mark the road as closed.
}

void Graph::openRoad(int roadId) {
    // TODO:
    // Validate roadId.
    // Mark the road as open.
}

void Graph::updateTravelTime(int roadId, long long travelTime) {
    // TODO:
    // Validate roadId and travelTime.
    // Update the road weight.
}

void Graph::displayGraph() const {
    // TODO:
    // Iterate through all nodes.
    // Iterate through each node's incident road IDs.
    // Find the neighboring node.
    // Print road ID, destination, travel time and status.
}