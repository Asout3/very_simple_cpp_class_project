#include <string>

class Bus {
private:
    std::string    busId;
    unsigned short busSeatCapacity = 0;
    bool           isAvailable     = false;
    bool           isBusDeleted    = false;

public:
    Bus();
    bool addBus();
};