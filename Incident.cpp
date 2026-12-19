#include "Incident.h"

Incident::Incident(int id, const std::string& type, int severity)
    : incidentID(id),
      type(type),
      severity(severity),
      resolved(false)
{
}

void Incident::updateSeverity(int newSeverity)
{
    severity = newSeverity;
}

void Incident::markResolved()
{
    resolved = true;
}

std::string Incident::getStatus() const
{
    if (resolved)
    {
        return "Resolved";
    }

    return "Active";
}

std::string Incident::getType() const
{
    return type;
}

int Incident::getIncidentID() const
{
    return incidentID;
}

int Incident::getSeverity() const
{
    return severity;
}

bool Incident::isResolved() const
{
    return resolved;
}