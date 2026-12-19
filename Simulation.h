#ifndef SIMULATION_H
#define SIMULATION_H

#include "Dispatcher.h"
#include "Incident.h"
#include "ResponseUnit.h"
#include "TerminalDashboard.h"

#include <memory>
#include <vector>

/*
 * Class: Simulation
 *
 * Responsibility:
 * Controls the Emergency Response Simulation.
 *
 * Creates incidents, coordinates emergency units,
 * tracks player progress, manages difficulty,
 * and allows multiple rounds within one session.
 */

class Simulation {
private:

    int currentTime;
    int score;

    // Feature #3: Game progress
    int difficulty;
    int roundNumber;
    int totalResolved;

    Dispatcher dispatcher;
    TerminalDashboard dashboard;

    std::vector<std::unique_ptr<Incident>> incidents;
    std::vector<std::unique_ptr<ResponseUnit>> units;

public:

    Simulation();

    // Select difficulty for the next round
    void setDifficulty(int level);

    // Play one emergency response round
    void startSimulation();

    // Generate an emergency incident
    void generateIncident();

    // End the gaming session
    void endSimulation();

    // Display overall session progress
    void showSessionSummary() const;

    // Return cumulative score
    int getScore() const;
};

#endif