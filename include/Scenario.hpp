#pragma once

#include "Graph.hpp"
#include "Models.hpp"

#include <unordered_map>
#include <vector>
#include <string>
#include <istream>

using namespace std;

struct Scenario {
    Graph graph;

    unordered_map<int, Ambulance> ambulances;
    unordered_map<int, Incident> incidents;

    vector<string> commands;

    explicit Scenario(int n) : graph(n) {}
};

Scenario loadScenario(istream& input);