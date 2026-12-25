#pragma once

#include "Scenario.hpp"

#include <string>
#include <vector>

using namespace std;

struct AssignedPair {
    int incidentId, ambulanceId;
    long long eta;
    vector<int> path;
};

struct PlanResult {
    int coverage = 0;
    long long worstETA = 0;
    vector<AssignedPair> pairs;
};

PlanResult buildPlan(const Scenario& sc);
void dispatch(Scenario& sc, const PlanResult& plan);
bool applyCommand(Scenario& sc, const string& line);
void executeCommand(Scenario& sc, const string& line);
