#ifndef SIMULATION_H
#define SIMULATION_H

#include "Dispatcher.h"
#include "Incident.h"
#include "ResponseUnit.h"

#include <memory>
#include <vector>

/*
 * Class: Simulation
 *
 * Responsibility:
 * Creates emergency incidents,
 * manages response units,
 * and coordinates the dispatch process.
 */

class Simulation {
private:
    int currentTime;
    int score;

    Dispatcher dispatcher;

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