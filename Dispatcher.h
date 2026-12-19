#ifndef DISPATCHER_H
#define DISPATCHER_H

#include <string>
#include <vector>

class Incident;
class ResponseUnit;

/*
 * Class: Dispatcher
 *
 * Responsibility:
 * Manages emergency incidents,
 * assigns appropriate response units,
 * and resolves incidents.
 *
 * Incident and unit pointers are non-owning.
 */

class Dispatcher {
private:
    std::string name;

    std::vector<Incident*> activeIncidents;
    std::vector<ResponseUnit*> availableUnits;

public:
    Dispatcher(const std::string& name);

    void addIncident(Incident* incident);
    void addResponseUnit(ResponseUnit* unit);

    void assignUnit(
        Incident* incident,
        ResponseUnit* unit);

    void viewIncidents() const;
    void closeIncident(int incidentID);
};

#endif