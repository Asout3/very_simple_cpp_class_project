#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <iomanip>
#include <string>
#include <vector>

class helper {
private:
    bool isViewOnly = false;
    bool isAdmin    = false;
    bool isAllowed  = false;

public:
    // --- defined in Files/Helpers.cpp ---
    size_t hashPassword(const std::string& password);
    void   clearScreen();
    void   pauseForEnter();
    bool   authentication(std::string username, std::string password);
    bool   addUser();
    void   runApplication();

    // --- called in runApplication(), need definitions somewhere ---
    // void getAllBuses(const std::vector<Bus>& buses);
    // void getAllDrivers(const std::vector<Driver>& drivers);
    // void getAllRoutes(const std::vector<Route>& routes);
    // void getAvailableBuses(const std::vector<Bus>& buses);
    // void getAvailableDrivers(const std::vector<Driver>& drivers);
    // void getBus(const std::vector<Bus>& buses, int id, const std::vector<Route>& routes);
    // void getDriver(const std::vector<Driver>& drivers, int id, const std::vector<Route>& routes);
    // void getRoute(const std::vector<Route>& routes, int id);
    // void addBus(std::vector<Bus>& buses);
    // void addDriver(std::vector<Driver>& drivers);
    // void addRoute(std::vector<Route>& routes);
    // void AssignBus(std::vector<Bus>& buses, int busId, std::vector<Route>& routes, int routeId);
    // void AssignDriver(std::vector<Driver>& drivers, int driverId, std::vector<Route>& routes, int routeId);
    // void removeBus(std::vector<Bus>& buses, int id);
    // void removeDriver(std::vector<Driver>& drivers, int id);
    // void removeRoute(std::vector<Route>& routes, int id);
};