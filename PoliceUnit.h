#ifndef POLICEUNIT_H
#define POLICEUNIT_H

#include "ResponseUnit.h"

/*
 * Class: PoliceUnit
 *
 * Responsibility:
 * Responds to police-related emergencies.
 */

class PoliceUnit : public ResponseUnit {
private:
    int officerCount;

public:
    PoliceUnit(
        int id,
        const std::string& location,
        int officerCount);

    void respond() override;

    std::string getSpecialty() const override;

    void patrolArea();
    void arrestSuspect();
};

#endif