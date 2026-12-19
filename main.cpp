#include "Simulation.h"

#include <iostream>

/*
 * Major Project:
 * Emergency Response Simulation System
 *
 * Feature #2:
 * Animated Emergency Response Dashboard
 *
 * Demonstrates:
 * - Emergency incident generation
 * - Visual city map
 * - Animated emergency unit movement
 * - Unit dispatching
 * - Incident resolution
 * - Final simulation report
 */

int main()
{
    std::cout
        << "========================================\n"
        << "     EMERGENCY RESPONSE SIMULATION\n"
        << "========================================\n\n";

    std::cout
        << "Welcome to the Emergency Response\n"
        << "Simulation System!\n\n";

    std::cout
        << "This demonstration will simulate:\n"
        << "1. Fire Emergency\n"
        << "2. Medical Emergency\n"
        << "3. Police Emergency\n\n";

    std::cout
        << "Watch the terminal dashboard as each\n"
        << "emergency response unit travels toward\n"
        << "its assigned incident.\n\n";

    std::cout
        << "Press ENTER to begin the simulation...";

    std::cin.get();


    // Create the simulation.
    Simulation simulation;

    // Start the visual emergency simulation.
    simulation.startSimulation();


    std::cout
        << "\nThank you for using ERSS!\n";

    return 0;
}