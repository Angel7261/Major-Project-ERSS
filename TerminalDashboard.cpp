#include "TerminalDashboard.h"
#include "Incident.h"
#include "ResponseUnit.h"

#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <sstream>
#include <algorithm>

/*
 * Emergency Response Simulation System
 *
 * GTA-Inspired Terminal City Map
 *
 * Features:
 * - Downtown buildings
 * - Residential neighborhoods
 * - Roads and intersections
 * - Parks and trees
 * - Waterfront district
 * - Emergency stations
 * - Animated emergency vehicles
 * - Road-based movement
 * - Response progress dashboard
 */

namespace Color
{
    const std::string RESET  = "\033[0m";

    const std::string RED    = "\033[91m";
    const std::string GREEN  = "\033[92m";
    const std::string YELLOW = "\033[93m";
    const std::string BLUE   = "\033[94m";
    const std::string CYAN   = "\033[96m";
    const std::string WHITE  = "\033[97m";
    const std::string GRAY   = "\033[90m";

    const std::string BOLD = "\033[1m";

    const std::string ROAD_BG     = "\033[48;5;238m";
    const std::string GRASS_BG    = "\033[48;5;22m";
    const std::string WATER_BG    = "\033[48;5;24m";
    const std::string CITY_BG     = "\033[48;5;236m";
    const std::string HOUSE_BG    = "\033[48;5;94m";
    const std::string BUILDING_BG = "\033[48;5;240m";
}

// Constructor
TerminalDashboard::TerminalDashboard()
    : mapWidth(34),
      mapHeight(13)
{
}

// Clear the terminal
void TerminalDashboard::clearScreen() const
{
    std::cout << "\033[2J\033[H";
}

// Draw one map frame
void TerminalDashboard::drawFrame(
    const Incident& incident,
    const ResponseUnit& unit,
    int unitX,
    int unitY,
    int targetX,
    int targetY,
    int progress,
    const std::string& message) const
{
    std::ostringstream screen;

    screen << Color::CYAN << Color::BOLD
           << "============================================================\n"
           << "          ERSS - EMERGENCY OPERATIONS CENTER\n"
           << "============================================================\n"
           << Color::RESET;

    screen << "\n";

    screen << Color::YELLOW
           << "[ LIVE CITY DISPATCH ]\n"
           << Color::RESET;

    screen << "\nIncident: "
           << incident.getIncidentID()
           << " | Type: "
           << incident.getType()
           << " | Severity: "
           << incident.getSeverity();

    screen << "\nUnit: "
           << unit.getUnitID()
           << " | Specialty: "
           << unit.getSpecialty()
           << "\n\n";

    /*
     * Generate city terrain.
     *
     * R = Road
     * D = Downtown
     * H = House
     * T = Tree
     * W = Water
     * G = Grass
     */

    std::vector<std::string> city(
        mapHeight,
        std::string(mapWidth, 'G')
    );

    for (int y = 0; y < mapHeight; y++)
    {
        for (int x = 0; x < mapWidth; x++)
        {
            // Road network
            if (x == 7 || x == 15 ||
                x == 23 || x == 31 ||
                y == 4 || y == 9)
            {
                city[y][x] = 'R';
            }

            // Waterfront district
            else if (x >= 27 && y <= 3)
            {
                city[y][x] = 'W';
            }

            // Central park
            else if (x >= 9 && x <= 13 &&
                     y >= 5 && y <= 8)
            {
                city[y][x] = 'T';
            }

            // Downtown buildings
            else if (x >= 16 && x <= 22 &&
                     y >= 1 && y <= 8)
            {
                city[y][x] = 'D';
            }

            // Residential neighborhoods
            else if ((x + y) % 3 == 0)
            {
                city[y][x] = 'H';
            }

            // Smaller green spaces
            else
            {
                city[y][x] = 'G';
            }
        }
    }

    /*
     * Determine emergency vehicle symbol.
     */

    char vehicle = 'U';

    if (unit.getSpecialty() == "Fire")
        vehicle = 'F';

    else if (unit.getSpecialty() == "Medical")
        vehicle = 'M';

    else if (unit.getSpecialty() == "Police")
        vehicle = 'P';

    // Station
    city[4][7] = 'S';

    // Incident location
    city[targetY][targetX] = 'X';

    // Current unit location
    city[unitY][unitX] = vehicle;

    /*
     * Draw map.
     */

    screen << Color::CYAN << Color::BOLD
           << "LOS SANTOS-INSPIRED OPERATIONS MAP\n"
           << Color::RESET;

    screen << "  +";

    for (int x = 0; x < mapWidth * 2; x++)
        screen << "-";

    screen << "+\n";

    for (int y = 0; y < mapHeight; y++)
    {
        screen << "  |";

        for (int x = 0; x < mapWidth; x++)
        {
            char tile = city[y][x];

            std::string foreground;
            std::string background;
            std::string symbol;

            switch (tile)
            {
                case 'R':
                    foreground = Color::YELLOW;
                    background = Color::ROAD_BG;

                    if (y == 4 || y == 9)
                        symbol = "--";
                    else
                        symbol = "| ";

                    if ((y == 4 || y == 9) &&
                        (x == 7 || x == 15 ||
                         x == 23 || x == 31))
                    {
                        symbol = "++";
                    }
                    break;

                case 'D':
                    foreground = Color::WHITE;
                    background = Color::BUILDING_BG;
                    symbol = "[]";
                    break;

                case 'H':
                    foreground = Color::YELLOW;
                    background = Color::HOUSE_BG;
                    symbol = "/\\";
                    break;

                case 'T':
                    foreground = Color::GREEN;
                    background = Color::GRASS_BG;
                    symbol = "^^";
                    break;

                case 'W':
                    foreground = Color::CYAN;
                    background = Color::WATER_BG;
                    symbol = "~~";
                    break;

                case 'G':
                    foreground = Color::GREEN;
                    background = Color::GRASS_BG;
                    symbol = "  ";
                    break;

                case 'S':
                    foreground = Color::CYAN + Color::BOLD;
                    background = Color::ROAD_BG;
                    symbol = "ST";
                    break;

                case 'X':
                    foreground = Color::RED + Color::BOLD;
                    background = Color::ROAD_BG;
                    symbol = "!!";
                    break;

                case 'F':
                    foreground = Color::RED + Color::BOLD;
                    background = Color::ROAD_BG;
                    symbol = "F>";
                    break;

                case 'M':
                    foreground = Color::GREEN + Color::BOLD;
                    background = Color::ROAD_BG;
                    symbol = "M>";
                    break;

                case 'P':
                    foreground = Color::BLUE + Color::BOLD;
                    background = Color::ROAD_BG;
                    symbol = "P>";
                    break;

                default:
                    foreground = Color::WHITE;
                    background = Color::CITY_BG;
                    symbol = "  ";
                    break;
            }

            screen << background
                   << foreground
                   << symbol
                   << Color::RESET;
        }

        screen << "|\n";
    }

    screen << "  +";

    for (int x = 0; x < mapWidth * 2; x++)
        screen << "-";

    screen << "+\n\n";

    /*
     * City district information.
     */

    screen << Color::CYAN
           << "CITY DISTRICTS\n"
           << Color::RESET;

    screen << "Downtown | Residential | Central Park | Waterfront\n\n";

    /*
     * Legend
     */

    screen << Color::CYAN
           << "MAP LEGEND\n"
           << Color::RESET;

    screen << Color::WHITE
           << "[] "
           << Color::RESET
           << "Building    ";

    screen << Color::YELLOW
           << "/\\ "
           << Color::RESET
           << "House    ";

    screen << Color::GREEN
           << "^^ "
           << Color::RESET
           << "Trees\n";

    screen << Color::CYAN
           << "~~ "
           << Color::RESET
           << "Water       ";

    screen << Color::RED
           << "!! "
           << Color::RESET
           << "Emergency    ";

    screen << Color::CYAN
           << "ST "
           << Color::RESET
           << "Station\n";

    screen << Color::RED
           << "F> "
           << Color::RESET
           << "Fire        ";

    screen << Color::GREEN
           << "M> "
           << Color::RESET
           << "Medical      ";

    screen << Color::BLUE
           << "P> "
           << Color::RESET
           << "Police\n\n";

    /*
     * Travel progress bar
     */

    screen << Color::CYAN
           << "RESPONSE PROGRESS\n"
           << Color::RESET;

    screen << "[";

    int filled = progress / 4;

    for (int i = 0; i < 25; i++)
    {
        if (i < filled)
        {
            screen << Color::GREEN << "#";
        }
        else
        {
            screen << Color::GRAY << "-";
        }
    }

    screen << Color::RESET
           << "] "
           << progress
           << "%\n\n";

    screen << Color::YELLOW
           << Color::BOLD
           << "DISPATCH STATUS: "
           << message
           << Color::RESET
           << "\n";

    clearScreen();

    std::cout << screen.str() << std::flush;
}

// Animate movement along city streets
void TerminalDashboard::animateResponse(
    const Incident& incident,
    const ResponseUnit& unit) const
{
    const int startX = 7;
    const int startY = 4;

    int targetX = 23;
    int targetY = 9;

    if (incident.getType() == "Fire")
    {
        targetX = 23;
        targetY = 9;
    }
    else if (incident.getType() == "Medical")
    {
        targetX = 15;
        targetY = 4;
    }
    else if (incident.getType() == "Police")
    {
        targetX = 31;
        targetY = 9;
    }

    /*
     * Road-based journey:
     * horizontal movement first,
     * then vertical movement.
     */

    int horizontalDistance = targetX - startX;
    int verticalDistance = targetY - startY;

    int totalDistance =
        horizontalDistance + verticalDistance;

    if (totalDistance <= 0)
        totalDistance = 1;

    for (int step = 0; step <= totalDistance; step++)
    {
        int unitX = startX;
        int unitY = startY;

        if (step <= horizontalDistance)
        {
            unitX = startX + step;
        }
        else
        {
            unitX = targetX;
            unitY =
                startY + step - horizontalDistance;
        }

        int progress =
            step * 100 / totalDistance;

        std::string message = "UNIT EN ROUTE";

        if (step == 0)
            message = "DISPATCH INITIATED";

        else if (step == totalDistance)
            message = "UNIT ARRIVED AT INCIDENT";

        drawFrame(
            incident,
            unit,
            unitX,
            unitY,
            targetX,
            targetY,
            progress,
            message
        );

        std::this_thread::sleep_for(
            std::chrono::milliseconds(120)
        );
    }
}