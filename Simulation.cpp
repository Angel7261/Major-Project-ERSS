#include "Simulation.h"

#include "PoliceUnit.h"
#include "FireUnit.h"
#include "MedicalUnit.h"

#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <chrono>
#include <utility>

/*
 * Constructor
 */

Simulation::Simulation()
    : currentTime(0),
      score(0),
      difficulty(2),
      roundNumber(0),
      totalResolved(0),
      dispatcher("Central Dispatch")
{
}


/*
 * Set difficulty for the next round.
 */

void Simulation::setDifficulty(int level)
{
    if (level >= 1 && level <= 3)
    {
        difficulty = level;
    }
    else
    {
        difficulty = 2;
    }
}


/*
 * Generate an emergency incident.
 */

void Simulation::generateIncident()
{
    int incidentNumber =
        static_cast<int>(incidents.size());

    int id = 101 + incidentNumber;

    std::string type;

    // Rotate between emergency types
    if (incidentNumber % 3 == 0)
    {
        type = "Fire";
    }
    else if (incidentNumber % 3 == 1)
    {
        type = "Medical";
    }
    else
    {
        type = "Police";
    }

    // Difficulty affects incident severity
    int severity = 2 + difficulty;

    auto incident = std::make_unique<Incident>(
        id,
        type,
        severity
    );

    // Register incident with dispatcher
    dispatcher.addIncident(incident.get());

    // Preserve incident in the session
    incidents.push_back(std::move(incident));

    std::cout
        << "\nNew Emergency Created!\n"
        << "Incident ID: " << id << "\n"
        << "Type: " << type << "\n"
        << "Severity: " << severity << "\n"
        << "Status: Active\n";
}


/*
 * Start one new round.
 */

void Simulation::startSimulation()
{
    roundNumber++;

    std::string difficultyName;
    int incidentCount;

    if (difficulty == 1)
    {
        difficultyName = "EASY";
        incidentCount = 2;
    }
    else if (difficulty == 2)
    {
        difficultyName = "NORMAL";
        incidentCount = 3;
    }
    else
    {
        difficultyName = "HARD";
        incidentCount = 5;
    }

    std::cout
        << "\n========================================\n"
        << "       EMERGENCY RESPONSE SIMULATION\n"
        << "========================================\n";

    std::cout
        << "\nROUND: " << roundNumber
        << "\nDIFFICULTY: " << difficultyName
        << "\nNEW EMERGENCIES: " << incidentCount
        << "\nCURRENT SCORE: " << score
        << "\n";

    /*
     * Create response units only once.
     *
     * Prevents duplicate units when
     * starting additional rounds.
     */

    if (units.empty())
    {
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

        // Register units once
        for (auto& unit : units)
        {
            dispatcher.addResponseUnit(unit.get());
        }
    }

    /*
     * Replenish fire resources
     * before each round.
     */

    for (auto& unit : units)
    {
        FireUnit* fireUnit =
            dynamic_cast<FireUnit*>(unit.get());

        if (fireUnit != nullptr)
        {
            fireUnit->refillWater();
        }
    }

    /*
     * Remember where the current
     * round's incidents begin.
     */

    std::size_t roundStart = incidents.size();

    int roundResolved = 0;

    /*
     * Generate new emergencies
     * based on difficulty.
     */

    for (int i = 0; i < incidentCount; i++)
    {
        generateIncident();
    }

    std::cout
        << "\nStarting emergency responses...\n";

    std::this_thread::sleep_for(
        std::chrono::seconds(1)
    );

    /*
     * Process only the incidents
     * created during this round.
     */

    for (std::size_t i = roundStart;
         i < incidents.size();
         i++)
    {
        Incident* incident = incidents[i].get();

        if (incident->isResolved())
        {
            continue;
        }

        bool unitFound = false;

        for (auto& unit : units)
        {
            if (
                incident->getType() == unit->getSpecialty()
                &&
                unit->getStatus() == "Available"
            )
            {
                unitFound = true;

                /*
                 * Feature #2:
                 * Animate emergency response.
                 */

                dashboard.animateResponse(
                    *incident,
                    *unit
                );

                /*
                 * Feature #1:
                 * Assign response unit.
                 */

                dispatcher.assignUnit(
                    incident,
                    unit.get()
                );

                /*
                 * Award points if resolved.
                 */

                if (incident->isResolved())
                {
                    score += 10;
                    totalResolved++;
                    roundResolved++;
                }

                break;
            }
        }

        if (!unitFound)
        {
            std::cout
                << "\nNo available unit for Incident "
                << incident->getIncidentID()
                << "\n";
        }

        currentTime++;

        std::this_thread::sleep_for(
            std::chrono::milliseconds(500)
        );
    }

    /*
     * Display results for this round.
     */

    std::cout << "\033[2J\033[H";

    std::cout
        << "========================================\n"
        << "            ROUND COMPLETE!\n"
        << "========================================\n";

    std::cout
        << "\nRound Number: " << roundNumber
        << "\nDifficulty: " << difficultyName
        << "\nIncidents This Round: " << incidentCount
        << "\nResolved This Round: " << roundResolved
        << "\n";

    std::cout
        << "\nROUND INCIDENT REPORT\n"
        << "----------------------------------------\n";

    for (std::size_t i = roundStart;
         i < incidents.size();
         i++)
    {
        std::cout
            << "Incident "
            << incidents[i]->getIncidentID()
            << " | "
            << incidents[i]->getType()
            << " | "
            << incidents[i]->getStatus()
            << "\n";
    }

    std::cout
        << "\n----------------------------------------\n"
        << "CUMULATIVE SCORE: " << score
        << "\nTOTAL RESOLVED: " << totalResolved
        << "\nROUNDS COMPLETED: " << roundNumber
        << "\n----------------------------------------\n";

    std::cout
        << "\nYou can continue playing another round!\n";
}


/*
 * End the gaming session.
 */

void Simulation::endSimulation()
{
    showSessionSummary();
}


/*
 * Display overall session results.
 */

void Simulation::showSessionSummary() const
{
    std::cout
        << "\n========================================\n"
        << "         ERSS SESSION STATISTICS\n"
        << "========================================\n";

    std::cout
        << "\nRounds Completed: "
        << roundNumber;

    std::cout
        << "\nTotal Incidents Generated: "
        << incidents.size();

    std::cout
        << "\nTotal Incidents Resolved: "
        << totalResolved;

    std::cout
        << "\nFinal Score: "
        << score;

    std::cout
        << "\nSimulation Time Steps: "
        << currentTime;

    std::cout
        << "\n\n========================================\n"
        << "          THANK YOU FOR PLAYING!\n"
        << "========================================\n";
}


/*
 * Return the current score.
 */

int Simulation::getScore() const
{
    return score;
}