#ifndef INCIDENT_H
#define INCIDENT_H

#include <string>

/*
 * Class: Incident
 *
 * Responsibility:
 * Represents an emergency incident.
 * Stores the incident ID, type, severity,
 * and resolution status.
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
    std::string getType() const;

    int getIncidentID() const;
    int getSeverity() const;

    bool isResolved() const;
};

#endif