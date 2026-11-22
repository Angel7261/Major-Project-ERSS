#ifndef INCIDENT_H
#define INCIDENT_H

#include <string>

/*
 * Class: Incident
 *
 * Responsibility:
 * Represents an emergency event occurring
 * within the simulation.
 */
class Incident {
private:
    int incidentID;
    std::string type;
    int severity;
    bool resolved;

public:
    Incident(int id, const std::string& type, int severity);

    void updateSeverity(int newSeverity);
    void markResolved();
    std::string getStatus() const;

    int getIncidentID() const;
};

#endif
