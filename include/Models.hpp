#pragma once


struct Road {
    int id = 0, from = 0 , to = 0;
    long long travelTime = 0;
    bool isOpen = true;
};

struct Ambulance {
    int id = 0 , location = 0;
    bool isAvailable = true;
    int assignedIncidentId = -1;
};

enum class IncidentStatus {
    Pending,
    Assigned,
    Completed,
    Cancelled
};

struct Incident {
    int id = 0;
    int location = 0;
    IncidentStatus status = IncidentStatus::Pending;

    int assignedAmbulanceId = -1;
};
