#ifndef MEDICALUNIT_H
#define MEDICALUNIT_H

#include "ResponseUnit.h"

/*
 * Class: MedicalUnit
 *
 * Responsibility:
 * Responds to medical emergencies.
 */

class MedicalUnit : public ResponseUnit {
private:
    int paramedicCount;

public:
    MedicalUnit(
        int id,
        const std::string& location,
        int paramedicCount);

    void respond() override;

    std::string getSpecialty() const override;

    void provideAid();
    void transportPatient();
};

#endif