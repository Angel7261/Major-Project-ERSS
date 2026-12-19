#include "Simulation.h"

#include "PoliceUnit.h"
#include "FireUnit.h"
#include "MedicalUnit.h"

#include <iostream>
#include <memory>

Simulation::Simulation()
    : currentTime(0),
      score(0),
      dispatcher("Central Dispatch")
{
}

void Simulation::generateIncident()
{
    int id = 101 + static_cast<int>(incidents.size());

    std::string type;

    if (id == 101)
    {
        type = "Fire";
    }
    else if (id == 102)
    {
        type = "Medical";
    }
    else
    {
        type = "Police";
    }

    int severity = 5;

    auto incident = std::make_unique<Incident>(
        id,
        type,
        severity
    );

    Incident* incidentPointer = incident.get();

    dispatcher.addIncident(incidentPointer);

    incidents.push_back(std::move(incident));

    std::cout << "\nNew Emergency Created!\n";
    std::cout << "Incident ID: " << id << "\n";
    std::cout << "Type: " << type << "\n";
    std::cout << "Status: Active\n";
}

void Simulation::startSimulation()
{
    std::cout << "================================\n";
    std::cout << "EMERGENCY RESPONSE SIMULATION\n";
    std::cout << "================================\n";

    std::cout << "\nSimulation Started!\n";

    // Create response units
    units.push_back(
        std::make_unique<FireUnit>(201, "Station A", 100)
    );

    units.push_back(
        std::make_unique<MedicalUnit>(202, "Hospital A", 3)
    );

    units.push_back(
        std::make_unique<PoliceUnit>(203, "Station B", 2)
    );

    // Register response units with dispatcher
    for (auto& unit : units)
    {
        dispatcher.addResponseUnit(unit.get());
    }

    // Generate three incidents
    for (int i = 0; i < 3; i++)
    {
        generateIncident();
    }

    std::cout << "\n--- INITIAL INCIDENTS ---\n";
    dispatcher.viewIncidents();

    // Dispatch the appropriate unit to each incident
    for (auto& incident : incidents)
    {
        for (auto& unit : units)
        {
            if (incident->getType() == unit->getSpecialty())
            {
                dispatcher.assignUnit(
                    incident.get(),
                    unit.get()
                );

                if (incident->isResolved())
                {
                    score += 10;
                }

                break;
            }
        }

        currentTime++;
    }

    std::cout << "\n--- FINAL INCIDENTS ---\n";
    dispatcher.viewIncidents();

    endSimulation();
}

void Simulation::endSimulation()
{
    std::cout << "\n================================\n";
    std::cout << "SIMULATION COMPLETE\n";
    std::cout << "================================\n";

    std::cout << "Final Score: " << score << "\n";
    std::cout << "Simulation Time Steps: "
              << currentTime << "\n";
}

int Simulation::getScore() const
{
    return score;
}