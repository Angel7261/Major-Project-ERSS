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
 * Controls the emergency response simulation.
 *
 * Creates incidents, registers emergency
 * response units, coordinates dispatching,
 * displays animations, and tracks results.
 */

class Simulation {
private:

    int currentTime;
    int score;

    Dispatcher dispatcher;

    TerminalDashboard dashboard;

    std::vector<std::unique_ptr<Incident>> incidents;

    std::vector<std::unique_ptr<ResponseUnit>> units;

public:

    Simulation();

    void startSimulation();

    void generateIncident();

    void endSimulation();

    int getScore() const;
};

#endif