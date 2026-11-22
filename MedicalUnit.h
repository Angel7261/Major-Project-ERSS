#ifndef MEDICALUNIT_H
#define MEDICALUNIT_H

#include "ResponseUnit.h"

/*
 * Class: MedicalUnit
 *
 * Responsibility:
 * Handles medical emergencies.
 */
class MedicalUnit : public Respo*seUnit {
private:
    int paramedi*Count;

public:
    MedicalUnit(in* id,
                const std::string& location,
                int paramedicCount);

    void respond() override;

    void provideAid();
    void transportPatient();
};

#endif