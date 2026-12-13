#include <string>
#include "Structs.h"

size_t hashPassword(const std::string& password);
bool authentication(std::string username, std::string password);
bool addUser();

bool addBus(Bus bus[]);
bool addDriver(Driver driver[]);
bool addRoute(Route route[]);

void getAllBuses(Bus bus[]);
void getAllDrivers(Driver driver[]);
void getAllRoutes(Route route[]);
void getAvailableBuses(Bus bus[]);
void getAvailableDrivers(Driver driver[]);

bool getBus(Bus bus[], unsigned short id, Route route[]);
bool getDriver(Driver driver[], unsigned short id, Route route[]);
bool getRoute(Route route[], unsigned short id);

bool AssignBus(Bus bus[], unsigned short bc, Route route[], unsigned short routeId);
bool AssignDriver(Driver driver[], unsigned short dc, Route route[], unsigned short rc);
bool MatchRoute(Route route[], unsigned short rc, Bus bus[], Driver driver[]);

bool removeBus(Bus bus[], unsigned short id);
bool removeDriver(Driver driver[], unsigned short id);
bool removeRoute(Route route[], unsigned short id);

void clearScreen();
void pauseForEnter();
void runApplication();