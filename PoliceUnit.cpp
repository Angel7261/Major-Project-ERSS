#include "PoliceUnit.h"
#include <iostream>

PoliceUnit::PoliceUnit(
    int id,
    const std::string& location,
    int officerCount)
    : ResponseUnit(id, location),
      officerCount(officerCount)
{
}

void PoliceUnit::respond()
{
    updateStatus("Responding");

    std::cout << "Police Unit " << unitID
              << " responding to emergency!\n";

    std::cout << "Officers available: "
              << officerCount << "\n";

    std::cout << "Police response completed.\n";
}

std::string PoliceUnit::getSpecialty() const
{
    return "Police";
}

void PoliceUnit::patrolArea()
{
    std::cout << "Police unit patrolling area.\n";
}

void PoliceUnit::arrestSuspect()
{
    std::cout << "Suspect arrest simulated.\n";
}