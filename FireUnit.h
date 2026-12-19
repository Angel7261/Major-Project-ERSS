#ifndef FIREUNIT_H
#define FIREUNIT_H

#include "ResponseUnit.h"

/*
 * Class: FireUnit
 *
 * Responsibility:
 * Responds to fire-related emergencies.
 */

class FireUnit : public ResponseUnit {
private:
    int waterSupply;

public:
    FireUnit(
        int id,
        const std::string& location,
        int waterSupply);

    void respond() override;

    std::string getSpecialty() const override;

    void extinguishFire();
    void refillWater();
};

#endif