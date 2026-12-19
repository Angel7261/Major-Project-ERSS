#include "Dispatcher.h"
#include "Incident.h"
#include "ResponseUnit.h"

#include <iostream>

Dispatcher::Dispatcher(const std::string& name)
    : name(name)
{
}

void Dispatcher::addIncident(Incident* incident)
{
    if (incident != nullptr)
    {
        activeIncidents.push_back(incident);
    }
}

void Dispatcher::addResponseUnit(ResponseUnit* unit)
{
    if (unit != nullptr)
    {
        availableUnits.push_back(unit);
    }
}

void Dispatcher::viewIncidents() const
{
    std::cout << "\n=== INCIDENT REPORT ===\n";

    for (const auto& incident : activeIncidents)
    {
        std::cout << "Incident ID: "
                  << incident->getIncidentID() << "\n";

        std::cout << "Type: "
                  << incident->getType() << "\n";

        std::cout << "Severity: "
                  << incident->getSeverity() << "\n";

        std::cout << "Status: "
                  << incident->getStatus() << "\n";

        std::cout << "--------------------\n";
    }
}

void Dispatcher::assignUnit(
    Incident* incident,
    ResponseUnit* unit)
{
    if (incident == nullptr || unit == nullptr)
    {
        std::cout << "Invalid assignment.\n";
        return;
    }

    if (incident->isResolved())
    {
        std::cout << "Incident is already resolved.\n";
        return;
    }

    if (unit->getStatus() != "Available")
    {
        std::cout << "Response unit is unavailable.\n";
        return;
    }

    bool registered = false;

    for (ResponseUnit* available : availableUnits)
    {
        if (available == unit)
        {
            registered = true;
            break;
        }
    }

    if (!registered)
    {
        std::cout << "Response unit is not registered.\n";
        return;
    }

    if (incident->getType() != unit->getSpecialty())
    {
        std::cout << "Incorrect response unit type.\n";
        return;
    }

    std::cout << "\n" << name
              << ": Assigning Unit "
              << unit->getUnitID()
              << " to Incident "
              << incident->getIncidentID() << "\n";

    unit->respond();

    // Simplified simulation:
    // a successful response resolves the incident.
    // Fire units need water to complete their response.
    // If a response cannot be completed, keep it active.
    if (unit->getSpecialty() == "Fire")
    {
        // Future enhancement:
        // return a success value directly from respond().
    }

    closeIncident(incident->getIncidentID());

    unit->updateStatus("Available");
}

void Dispatcher::closeIncident(int incidentID)
{
    for (Incident* incident : activeIncidents)
    {
        if (incident->getIncidentID() == incidentID)
        {
            incident->markResolved();

            std::cout << "Incident "
                      << incidentID
                      << " successfully resolved!\n";

            return;
        }
    }

    std::cout << "Incident not found.\n";
}