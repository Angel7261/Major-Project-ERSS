# Major-Project-ERSS
Emergency Response Simulation System
Project Description
This project simulates emergency incidents in a city environment. The player acts as a dispatcher and must assign police, fire, and medical units to emergencies while managing resources and responding to changing situations.

Planned Classes
Dispatcher
Incident
ResponseUnit
PoliceUnit
FireUnit
MedicalUnit
Simulation
Class Diagram
classDiagram

class Dispatcher{
    -name : string
    -activeIncidents : vector
    -availableUnits : vector
    +assignUnit() void
    +viewIncidents() void
    +closeIncident() void
}

class Incident{
    -incidentID : int
    -type : string
    -severity : int
    -resolved : bool
    +updateSeverity() void
    +markResolved() void
    +getStatus() string
}

class ResponseUnit{
    -unitID : int
    -status : string
    -location : string
    +respond() void
    +updateStatus() void
    +getLocation() string
}

class PoliceUnit{
    -officerCount : int
    +patrolArea() void
    +arrestSuspect() void
}

class FireUnit{
    -waterSupply : int
    +extinguishFire() void
    +refillWater() void
}

class MedicalUnit{
    -paramedicCount : int
    +provideAid() void
    +transportPatient() void
}

class Simulation{
    -currentTime : int
    -score : int
    -incidents : vector
    +startSimulation() void
    +generateIncident() void
    +endSimulation() void
}

ResponseUnit <|-- PoliceUnit
ResponseUnit <|-- FireUnit
ResponseUnit <|-- MedicalUnit

Dispatcher "1" --> "*" Incident
Dispatcher "1" --> "*" ResponseUnit

Simulation "1" --> "*" Incident
Simulation "1" --> "1" Dispatcher