
#include <iostream>

using namespace std;

struct Bus {
    unsigned short busId;
    unsigned short busSeatCapacity;
    bool isAvailable;
    bool isBusDeleted = false;
};

struct Driver {
    string driverFullName;
    unsigned short driverId;
    float driverFavorableDistance;
    bool isAvailable;
    bool isDriverDeleted = false;
};

struct Route {
    unsigned short routeId;          
    string busStartingPoint;
    string busDestinationPoint;
    float distanceInKm;
    bool isRouteDeleted = false;

    Bus assignedBus;
    Driver assignedDriver;
};