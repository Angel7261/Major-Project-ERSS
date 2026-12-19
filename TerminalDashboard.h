#ifndef TERMINALDASHBOARD_H
#define TERMINALDASHBOARD_H

#include <string>

class Incident;
class ResponseUnit;

/*
 * Class: TerminalDashboard
 *
 * Responsibility:
 * Displays a visual emergency response dashboard
 * inside the terminal.
 *
 * Shows a simulated city map, emergency locations,
 * response unit movement, and dispatch progress.
 */

class TerminalDashboard {
private:

    int mapWidth;
    int mapHeight;

    void clearScreen() const;

    void drawFrame(
        const Incident& incident,
        const ResponseUnit& unit,
        int unitX,
        int unitY,
        int targetX,
        int targetY,
        int progress,
        const std::string& message
    ) const;

public:

    TerminalDashboard();

    void animateResponse(
        const Incident& incident,
        const ResponseUnit& unit
    ) const;
};

#endif