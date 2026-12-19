#include "Simulation.h"

#include <iostream>
#include <string>

/*
 * Major Project:
 * Emergency Response Simulation System
 *
 * Feature #3:
 * Endless Emergency Response Mode
 *
 * Allows players to:
 * - Select difficulty
 * - Play multiple rounds
 * - Continue after completing emergencies
 * - Change difficulty between rounds
 * - Maintain cumulative scores
 * - Exit the game
 */

int main()
{
    std::cout
        << "========================================\n"
        << "     EMERGENCY RESPONSE SIMULATION\n"
        << "              ENDLESS MODE\n"
        << "========================================\n";

    std::cout
        << "\nWelcome to the Emergency Response\n"
        << "Simulation System!\n";

    // One Simulation object for the entire session
    Simulation simulation;

    bool playing = true;

    std::string input;

    while (playing)
    {
        std::cout
            << "\n========================================\n"
            << "               MAIN MENU\n"
            << "========================================\n"
            << "1. EASY MODE   - 2 Emergencies\n"
            << "2. NORMAL MODE - 3 Emergencies\n"
            << "3. HARD MODE   - 5 Emergencies\n"
            << "4. VIEW SESSION STATISTICS\n"
            << "5. EXIT GAME\n"
            << "========================================\n";

        std::cout
            << "\nSelect an option (1-5): ";

        if (!std::getline(std::cin, input))
        {
            break;
        }

        /*
         * Start a new emergency round.
         */

        if (
            input == "1" ||
            input == "2" ||
            input == "3"
        )
        {
            int difficulty = input[0] - '0';

            simulation.setDifficulty(difficulty);

            std::cout
                << "\nDifficulty selected!\n"
                << "Press ENTER to begin the next round...";

            if (!std::getline(std::cin, input))
            {
                break;
            }

            simulation.startSimulation();

            /*
             * Return to menu after round.
             */

            std::cout
                << "\nPress ENTER to return to the menu...";

            if (!std::getline(std::cin, input))
            {
                break;
            }
        }

        /*
         * View session statistics.
         */

        else if (input == "4")
        {
            simulation.showSessionSummary();

            std::cout
                << "\nPress ENTER to return to the menu...";

            if (!std::getline(std::cin, input))
            {
                break;
            }
        }

        /*
         * Exit the game.
         */

        else if (input == "5")
        {
            playing = false;
        }

        /*
         * Invalid menu option.
         */

        else
        {
            std::cout
                << "\nInvalid selection.\n"
                << "Please choose an option from 1 to 5.\n";
        }
    }

    /*
     * Display final session results.
     */

    simulation.endSimulation();

    return 0;
}