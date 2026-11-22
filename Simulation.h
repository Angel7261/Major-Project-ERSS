#ifndef SIMULATION_H
#define SIMULATION_H

#include <vector>

class Incident;
class Dispatcher;

/*
 * Class: Simulation
 *
 * Responsibility:
 * Controls the simulation,
 * generates incidents,
 * and tracks overall progress.
 */
class Simulation {
private:
    int currentTime;
    int score;

    std::vector<Incident*> incidents;
    Dispatcher* dispatcher;

public:
    Simulation();

    void startSimulation();
    void generateIncident();
    void endSimulation();

    int getScore() const;
};

#endif