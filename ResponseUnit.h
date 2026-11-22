#ifndef RESPONSEUNIT_H
#define RESPONSEUNIT_H

#include <string>

/*
 * Class: ResponseUnit
 *
 * Responsibility:
 * Base class for emergency response units.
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

    void updateStatus(const std::string& newStatus);
    std::string getLocation() const;
};

#endif