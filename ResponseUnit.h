#ifndef RESPONSEUNIT_H
#define RESPONSEUNIT_H

#include <string>

/*
 * Class: ResponseUnit
 *
 * Responsibility:
 * Represents an emergency response unit.
 * Provides shared information and behavior
 * for police, fire, and medical units.
 */

class ResponseUnit {
protected:
    int unitID;
    std::string status;
    std::string location;

public:
    ResponseUnit(int id, const std::string& location);

    virtual ~ResponseUnit() = default;

    virtual void respond() = 0;

    virtual std::string getSpecialty() const = 0;

    void updateStatus(const std::string& newStatus);

    std::string getLocation() const;
    std::string getStatus() const;

    int getUnitID() const;
};

#endif