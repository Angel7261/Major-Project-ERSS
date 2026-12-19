#include "ResponseUnit.h"

ResponseUnit::ResponseUnit(
    int id,
    const std::string& location)
    : unitID(id),
      status("Available"),
      location(location)
{
}

void ResponseUnit::updateStatus(
    const std::string& newStatus)
{
    status = newStatus;
}

std::string ResponseUnit::getLocation() const
{
    return location;
}

std::string ResponseUnit::getStatus() const
{
    return status;
}

int ResponseUnit::getUnitID() const
{
    return unitID;
}