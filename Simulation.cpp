#include "Simulation.h"

#include "PoliceUnit.h"
#include "FireUnit.h"
#include "MedicalUnit.h"

#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <utility>

/*
 * Constructor
 */

Simulation::Simulation()
    : currentTime(0),
      score(0),
      dispatcher("Central Dispatch")
{
}


/*
 * Create emergency incidents.
 */

void Simulation::generateIncident()
{
    int id =
        101 + static_cast<int>(incidents.size());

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

    // Register incident with Dispatcher.
    dispatcher.addIncident(incident.get());

    // Store incident inside Simulation.
    incidents.push_back(std::move(incident));

    std::cout
        << "New Emergency Created!\n"
        << "Incident ID: " << id << "\n"
        << "Type: " << type << "\n"
        << "Status: Active\n\n";
}


/*
 * Start the simulation.
 */

void Simulation::startSimulation()
{
    std::cout
        << "========================================\n"
        << "   EMERGENCY RESPONSE SIMULATION SYSTEM\n"
        << "========================================\n\n";

    std::cout << "Starting emergency simulation...\n\n";


    // Create emergency response units.

    units.push_back(
        std::make_unique<FireUnit>(
            201,
            "Fire Station A",
            100
        )
    );

    units.push_back(
        std::make_unique<MedicalUnit>(
            202,
            "Hospital A",
            3
        )
    );

    units.push_back(
        std::make_unique<PoliceUnit>(
            203,
            "Police Station B",
            2
        )
    );


    // Register emergency response units.

    for (auto& unit : units)
    {
        dispatcher.addResponseUnit(unit.get());
    }


    // Generate three emergencies.

    for (int i = 0; i < 3; i++)
    {
        generateIncident();
    }


    std::cout << "\nINITIAL INCIDENT REPORT\n";

    dispatcher.viewIncidents();


    std::this_thread::sleep_for(
        std::chrono::seconds(2)
    );


    /*
     * Process each emergency.
     *
     * Find a matching response unit,
     * display its movement,
     * then dispatch it.
     */

    for (auto& incident : incidents)
    {
        if (incident->isResolved())
        {
            continue;
        }

        bool unitFound = false;

        for (auto& unit : units)
        {
            if (
                incident->getType() ==
                unit->getSpecialty()
                &&
                unit->getStatus() == "Available"
            )
            {
                unitFound = true;

                // Display animated response.
                dashboard.animateResponse(
                    *incident,
                    *unit
                );


                // Assign response unit.
                dispatcher.assignUnit(
                    incident.get(),
                    unit.get()
                );


                // Award points if resolved.
                if (incident->isResolved())
                {
                    score += 10;
                }

                break;
            }
        }


        if (!unitFound)
        {
            std::cout
                << "No available unit for Incident "
                << incident->getIncidentID()
                << "\n";
        }


        currentTime++;


        std::this_thread::sleep_for(
            std::chrono::seconds(2)
        );
    }


    // Display final results.
    endSimulation();
}


/*
 * End simulation and show results.
 */

void Simulation::endSimulation()
{
    std::cout << "\033[2J\033[H";

    std::cout
        << "==================================================\n"
        << "          EMERGENCY RESPONSE FINAL REPORT\n"
        << "==================================================\n\n";

    dispatcher.viewIncidents();


    int resolvedCount = 0;

    for (const auto& incident : incidents)
    {
        if (incident->isResolved())
        {
            resolvedCount++;
        }
    }


    std::cout
        << "\nSIMULATION STATISTICS\n"
        << "--------------------------------------------------\n";

    std::cout
        << "Total Incidents: "
        << incidents.size()
        << "\n";

    std::cout
        << "Resolved Incidents: "
        << resolvedCount
        << "\n";

    std::cout
        << "Final Score: "
        << score
        << "\n";

    std::cout
        << "Simulation Time Steps: "
        << currentTime
        << "\n";


    std::cout
        << "\n==================================================\n"
        << "              SIMULATION COMPLETE\n"
        << "==================================================\n";
}


/*
 * Return simulation score.
 */

int Simulation::getScore() const
{
    return score;
}