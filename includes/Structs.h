#include <string>

struct Bus {
    unsigned short busId;
    unsigned short busSeatCapacity;
    bool isAvailable;
    bool isBusDeleted = false;
};

struct Driver {
    std::string driverFullName;
    unsigned short driverId;
    float driverFavorableDistance;
    bool isAvailable;
    bool isDriverDeleted = false;
};

struct Route {
    unsigned short routeId;
    std::string busStartingPoint;
    std::string busDestinationPoint;
    float distanceInKm;
    bool isRouteDeleted = false;

    Bus assignedBus;
    Driver assignedDriver;
};