#ifndef POLICEUNIT_H
#define POLICEUNIT_H

#include "ResponseUnit.h"

/*
 * Class: PoliceUnit
 *
 * Responsibility:
 * Handles crime-related incidents.
 */
class PoliceUnit : public ResponseUnit {
private:
    int officerCount;

public:
    PoliceUnit(int id,
               const std::string& location,
               int officerCount);

    void respond() override;

    void patrolArea();
    void arrestSuspect();
};

#endif