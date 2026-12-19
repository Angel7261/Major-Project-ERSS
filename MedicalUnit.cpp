#include "MedicalUnit.h"
#include <iostream>

MedicalUnit::MedicalUnit(
    int id,
    const std::string& location,
    int paramedicCount)
    : ResponseUnit(id, location),
      paramedicCount(paramedicCount)
{
}

void MedicalUnit::respond()
{
    updateStatus("Responding");

    std::cout << "Medical Unit " << unitID
              << " responding to emergency!\n";

    provideAid();
}

std::string MedicalUnit::getSpecialty() const
{
    return "Medical";
}

void MedicalUnit::provideAid()
{
    std::cout << "Medical aid provided by "
              << paramedicCount
              << " paramedics.\n";
}

void MedicalUnit::transportPatient()
{
    std::cout << "Patient transport simulated.\n";
}