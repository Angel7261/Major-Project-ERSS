#ifndef FIREUNIT_H
#define FIREUNIT_H

#include "ResponseUnit.h"

/*
 * Class: FireUnit
 *
 * Responsibility:
 * Handles fire-related emergencies.
 */
class FireUnit : public Respo*seUnit {
private:
    int waterSupply;

public:
    FireUnit(int id,
             const std::string& location,
             int waterSupply);

    void respond() override;

    void extinguishFire();
    void refillWater();
};

#endif