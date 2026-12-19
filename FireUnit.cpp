#include "FireUnit.h"
#include <iostream>

FireUnit::FireUnit(
    int id,
    const std::string& location,
    int waterSupply)
    : ResponseUnit(id, location),
      waterSupply(waterSupply)
{
}

void FireUnit::respond()
{
    updateStatus("Responding");

    std::cout << "Fire Unit " << unitID
              << " responding to emergency!\n";

    extinguishFire();
}

std::string FireUnit::getSpecialty() const
{
    return "Fire";
}

void FireUnit::extinguishFire()
{
    if (waterSupply > 0)
    {
        std::cout << "Fire suppression completed.\n";
        waterSupply--;
    }
    else
    {
        std::cout << "Water supply unavailable.\n";
    }
}

void FireUnit::refillWater()
{
    waterSupply = 100;
}