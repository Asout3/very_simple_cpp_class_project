#include <iostream>
#include <limits>
#include "Functions.h"

using namespace std;

// This is the maximum amount of buses, drivers, and routes allowed in the system.
const unsigned short MAX_BUSES = 10000;
const unsigned short MAX_DRIVERS = 10000;
const unsigned short MAX_ROUTES = 10000;

// variables which helps the program well...
unsigned short currentBusId = 0;
unsigned short currentDriverId = 0;
unsigned short currentRouteId = 0;
unsigned short currentAdminRow = 1;
unsigned short currentUserRow = 1;

bool isViewOnly = false;
bool isAdmin = false;
bool isAllowed = false;

// This is the hash function i got from googling and i don't know why i used it
// because if someone get to the code they can see the password the hardcoded one 
// but it is really important to hash our data's so this would be cool for our project.
size_t hashPassword(const string& password) {
	  return std::hash<string>{}(password);
}

// This is the 2D array i used to store admin accounts and non-admin accounts it would be
// alot better if i used struct but we submitted 3 structs so i don't want to fuck it up so
// this is the best option we got and it works.
// how it works is only 3 account is allowed for admin user and 5 account for non-admin user
// so as you can see there is 3 and 5 row in two different arrays and the first column is where we
// store username and the other one is where we store password.
// we stored it using hashPassword function which i talked about earlier and i wraped it with to_string
// i don't know i got it from google it returns error so i got to check it so wrapping it with to_string
// would solve the error since the datatype is string it would store out hash as a string.
string admin[3][2] ={
        {"admin", to_string(hashPassword("1234"))}
    };
string viewOnly[5][2] = {
        {"user", to_string(hashPassword("meowmeow"))}
    };

// i didn't sanitize the user input so ya.
// i didn't have that much time to deal with.

// This adds a new bus to the system.
// @input bus it takes bus[] as an input we have a struct which we put it in array then now we pass that array to
//	this function.
// It just does nothing but add bus it asks some question like bus seat capacity and we check how much a the admin 
//	putted because there is no kind of bus with more that 80 seat unless it is a flying bus.
// it just does its shit and returns true if it succeed or false if it is not.
bool addBus(Bus bus[]) {
    cin.ignore(); // This lines helps with the inputs issues it helps better user experience.   
    cout << "please enter bus seat capacity: ";
    cin >> bus[currentBusId].busSeatCapacity;

    //check if the bus seats are unrealistic
    if(bus[currentBusId].busSeatCapacity > 80 || bus[currentBusId].busSeatCapacity < 12) {
        cout << "Check the bus seat capacity take a look at it again." << endl;
        return false;
    }

    // checks if the bus already existed or not.
    if(bus[currentBusId].busId != 0) {
        cout << "Bus already exist." << endl;
        return false;
    }

    // updates bus availability and the bus Id.
    bus[currentBusId].isAvailable = true;
    bus[currentBusId].busId = currentBusId;

    cout << " " << endl;
    cout << "+=====Bus saved successful=====+" << endl;
    cout << "Bus Id: " << bus[currentBusId].busId << endl;
    cout << "Bus seat capacity: " << bus[currentBusId].busSeatCapacity << endl;
    cout << "Bus Availability: ";
    if(bus[currentBusId].isAvailable) cout << "True" << endl;
    else cout << "False" << endl;
    cout << "+==============================+" << endl;

    // update the currentBusId we used for counter, important here.
    currentBusId++;
    return true;
}

// This function is also similar as the previous one this one just do it for driver it just driver to the system.
// @Input it takes driver array as an input which i explained earlier in the addBus function so take a look at it.
bool addDriver(Driver driver[]) {
    cin.ignore();    
    cout << "Please enter the driver full name: ";
    getline(cin,driver[currentDriverId].driverFullName);
    cout << "please enter the driver favorable distance: ";
    cin >> driver[currentDriverId].driverFavorableDistance;

    // check if the driver favorable distance is ok because he can't go more than 800km and less than 20km that one is 
    // too big the other one is too little to allow.
    if(driver[currentDriverId].driverFavorableDistance > 800 || driver[currentDriverId].driverFavorableDistance < 20){
        cout << "There is a problem in the favorable distance it is either to large or too small" << endl;
        return false;
    }

    // check if the driver already exist.
    if(driver[currentDriverId].driverId != 0) {
        cout << "driver already exist" << endl;
        return false;
    }

    // updating state variable id and availability.
    driver[currentDriverId].driverId = currentDriverId;
    driver[currentDriverId].isAvailable = true;

    cout << " " << endl;
    cout << "+=====Driver saved successful=====+" << endl;
    cout << "Driver full name: " << driver[currentDriverId].driverFullName << endl;
    cout << "Driver favorable distance: " << driver[currentDriverId].driverFavorableDistance << "KM" << endl;
    cout << "Driver ID: " << driver[currentDriverId].driverId << endl;
    cout << "Driver Availability: ";
    if(driver[currentDriverId].isAvailable) cout << "True" << endl;
    else cout << "False" << endl;
    cout << "+==================================+" << endl;
    cout << " " << endl;

    // update or increment the id this is we i just write about before in add bus this one is just for driver.
    currentDriverId++;
    return true;
}


// this is the same as the two previous but this one adds route.
// it takes route[] as an input.
bool addRoute(Route route[]) {
    cin.ignore(); 
    cout << "please Input route starting point: ";
    getline(cin, route[currentRouteId].busStartingPoint);
    cout << "Please Input route stooping point: ";
    getline(cin, route[currentRouteId].busDestinationPoint);
    cout << "please Input the route distance: ";
    cin >> route[currentRouteId].distanceInKm;
    route[currentRouteId].routeId = currentRouteId; 

    // check if the route already exists.
    // the trick to check if it exist or not is like
    // check if the route have a bus so like most of the route have bus if not the needed one
    // so ya.
    if(route[currentRouteId].assignedBus.busId != 0) {
        cout << "route is already exist" << endl;
        return false;
    }
    
    cout << " " << endl;
    cout << "+=========Route saved successful=========+" << endl;
    cout << "Notice :- Bus and driver not assigned please assign it." << endl;
    cout << "From: " << route[currentRouteId].busStartingPoint << endl;
    cout << "to: " << route[currentRouteId].busDestinationPoint << endl;
    cout << "Distance: " << route[currentRouteId].distanceInKm << "KM" << endl;
    cout << "Route Id: " << route[currentRouteId].routeId << endl;
    cout << "+========================================+" << endl;
    cout << " " << endl;
    currentRouteId++;

    return true;
}

// This one is getter function it gets all the buses out there list them out it just like retrieve and list them out
// nothing new.
// @input takes bus[] as input by now u must be families with struct arrays as an input.
// so this function doesn't accept other than bus array as i said so like to get all the uses it uses the currentBusId
// state variable so using that saves us time and memory instead of just looping it through 10k times so it loops through
// and gets every thing that exist it even list the deleted ones. i am so fucking sick of dis shit.
void getAllBuses(Bus bus[]) {
	unsigned short busCount = 0;
    for(int i = 0; i < currentBusId; i++) {
        if(bus[i].isBusDeleted){
        	cout << " " << endl;
        	cout << "+==================================+" << endl;
            cout << "		Showing Deleted bus id: " << i << endl;
            cout << "+==================================+" << endl;
            cout << " " << endl;
            continue;
        }
        cout << " " << endl;
        cout << "+==========bus Id " << i << "=========+" << endl;
        cout << "Bus Id: " << bus[i].busId << endl;
        cout << "Bus seat capacity: " << bus[i].busSeatCapacity << endl;
        cout << "Bus Availability: ";
        if(bus[i].isAvailable) cout << "True" << endl;
        else cout << "False" << endl;
        cout << "+===================================+" << endl;
        cout << " " << endl;
        busCount++;
    }

    if(busCount == 0){
    	cout << " " << endl;
    	cout << "+==================================+" << endl;
    	cout << "     There is no saved bus" << endl;
    	cout << "+==================================+" << endl;
    	cout << " " << endl;
    }        
}

// This one is also getter and it gets all the drivers and shit nothing else
// it gets them all and guess what it takes as an input your right...
void getAllDrivers(Driver driver[]) {
	unsigned short driverCount = 0;
    for(int i = 0; i < currentDriverId; i++){
        if(driver[i].isDriverDeleted) {
        	cout << " " << endl;
        	cout << "+==================================+" << endl;
            cout << "	  Showing deleted driver id " << i << endl;
            cout << "+==================================+" << endl;
            cout << " " << endl;
            continue;
        }
        cout << " " << endl;
        cout << "+========driver Id " << i << "=========+" << endl;
        cout << "Driver full name: " << driver[i].driverFullName << endl;
        cout << "Driver Id: " << driver[i].driverId << endl;
        cout << "Driver favorable distance: " << driver[i].driverFavorableDistance << endl;
        cout << "Driver Availability: ";
        if(driver[i].isAvailable) cout << "True" << endl;
        else cout << "False" << endl;
        cout << "+======================================+" << endl;
        cout << " " << endl;
        driverCount++;
    }

    if(driverCount == 0){
    	cout << " " << endl;
    	cout << "+==================================+" << endl;
    	cout << "     There is no saved driver" << endl;
    	cout << "+==================================+" << endl;
    	cout << " " << endl;
    }
}

// This function gets all the routes as the function before this does. so nothing new.
void getAllRoutes(Route route[]) {
	unsigned short routeCount = 0;
    for(int i = 0; i < currentRouteId; i++) {
        if(route[i].isRouteDeleted) {
        	cout << " " << endl;
        	cout << "+==================================+" << endl;
            cout << "       showing deleted route " << i << endl;
            cout << "+==================================+" << endl;
            cout << " " << endl;
            continue;
        }

        cout << " " << endl;
        cout << "+========== route Id " << route[i].routeId << "=======+" << endl;
        cout << "From: " << route[i].busStartingPoint << endl;
        cout << "to: " << route[i].busDestinationPoint << endl;
        cout << "Distance: " << route[i].distanceInKm << endl;
        cout << "assigned bus Driver name: " << route[i].assignedDriver.driverFullName << endl;
        cout << "assigned Driver id: " << route[i].assignedDriver.driverId << endl;
        cout << "assigned Bus id: " << route[i].assignedBus.busId << endl;
        cout << "+==================================================+" << endl;
        cout << " " << endl;
        routeCount++;
    }

	if(routeCount == 0){
    	cout << " " << endl;
    	cout << "+==================================+" << endl;
    	cout << "     There is no saved route" << endl;
    	cout << "+==================================+" << endl;
    	cout << " " << endl;
    }    
}


// This function get all available buses and i don't even know why i added this to the original doc which i gave to the teacher
// like it gets all buses which is not assigned to any route so it will list them out.
// @Input it takes bus[] as an input
// it just loops through them and like if the returns true when we check for its availability we list it out other wise 
// we will not print it that is what it does nothing else i talked about the use of currentBusId before
// i talked about it in getAllBuses function so it is really helpful.
void getAvailableBuses(Bus bus[]) {
	unsigned short busCount = 0;
    for(int i = 0; i < currentBusId; i++){
        if(bus[i].isAvailable) {
            if(bus[i].isBusDeleted) {
            	cout << " " << endl;
            	cout << "+==================================+" << endl;
                cout << "  Showing deleted bus id: " << i << endl;
                cout << "+==================================+" << endl;
                cout << " " << endl;
                continue;
            }
            cout << " " << endl;
            cout << "+========bus Id " << i << "==========" << endl;
            cout << "Bus Id: " << bus[i].busId << endl;
            cout << "Bus seat capacity: " << bus[i].busSeatCapacity << endl;
            cout << "Bus Availability: ";
            if(bus[i].isAvailable) cout << "True" << endl;
            else cout << "False" << endl;
            cout << "=======================================" << endl;
            cout << " " << endl;
            busCount++;
        }
    }
        if(busCount == 0){
    		cout << " " << endl;
    		cout << "+==================================+" << endl;
    		cout << "     There is no available bus" << endl;
    		cout << "+==================================+" << endl;
    		cout << " " << endl;
    	}  
}

// my tear just dropped when i know i haven't reached the 75% of this stupid codebase.
// this is the the same idea as before which i did for getting available buses so ya.
// @Input takes driver[] as an input.
void getAvailableDrivers(Driver driver[]) {
	unsigned short driverCount = 0;
    for(int i = 0; i < currentDriverId; i++) {
        if(driver[i].isDriverDeleted) {
        	cout << " " << endl;
        	cout << "+==================================+" << endl;
            cout << "		Showing deleted driver: " << i << endl;
            cout << "+==================================+" << endl;
            continue;
        }

        if(!driver[i].isAvailable) continue;

        cout << " " << endl;
        cout << "============driver Id " << i << "===========" << endl;
        cout << "Driver full name: " << driver[i].driverFullName << endl;
        cout << "Driver Id: " << driver[i].driverId << endl;
        cout << "Driver favorable distance: " << driver[i].driverFavorableDistance << endl;
        cout << "Driver Availability: ";
        if(driver[i].isAvailable) cout << "True" << endl;
        else cout << "False" << endl;
        cout << "=============================================" << endl;
        cout << " " << endl;
        driverCount++;
    }

    if(driverCount == 0){
    	cout << " " << endl;
    	cout << "+==================================+" << endl;
    	cout << "     There is no available driver" << endl;
    	cout << "+==================================+" << endl;
    	cout << " " << endl;
    }  
}

// This function gets us bus we want it is getter function so it just show us what we want.
// it takes as an input the bus[], and the bus id, and the route. i used the bus index as an id so what!!!
// it just works fine. there are some shit to look at i will explain.
bool getBus(Bus bus[], unsigned short id, Route route[]) {
	// this rout is miss spelled route and i will not fix it cuz i am too lazy but it is just local variable
	// to track route and id like we assign it the route assigned to this bus. like which route is assigned to this bus.
    unsigned short rout = 0;
    // bRoute is like bool route which is does this bus have assigned to any route we are just trying to know that ok.
    bool bRout = false;

    // check if there is problem with the ids.
    if (id >= currentBusId || bus[id].busId != id) {  
    	cout << " " << endl;
    	cout << "+=========================+" << endl;
        cout << "    bus Id doesn't exist" << endl;
        cout << "+=========================+" << endl;
        return false;
    }

    // is the bus deleted i talked to the teacher if we can add some variable and i added a function which delete routes
    // and i can't undo it now so i have to deal with it so this is how i deal with it.
    if(bus[id].isBusDeleted) {
    	cout << " " << endl;
    	cout << "+=================================+" << endl;
        cout << "   can not show deleted bus" << endl;
        cout << "+=================================+" << endl;
        cout << " " << endl;
        return false;
    }

    	cout << "=============bus Id " << bus[id].busId << "============" << endl;
    	cout << "Bus Id: " << bus[id].busId << endl;
    	cout << "Bus seat capacity: " << bus[id].busSeatCapacity << endl;
    	cout << "Bus Availability: ";
        	if(bus[id].isAvailable){
            	cout << "True" << endl;
        	} else { 
            	cout << "False" << endl; 
            	// This is me checking if this current bus is assigned to any route.
            	// i have talked about the currentRouteId like it is the max it save us from looping from 10k times.
            	// the check if route[i] has any assigned bus with identical id of ours. if it is true
            	// we got our bus then save it to rout and make bRout true for other work.
            	for(int i = 0; i < currentRouteId; i++) {
                	if(route[i].assignedBus.busId == bus[id].busId){
                    	rout = i;
                    	bRout = true;
                    	break;
                	}
            	}
        	}
        // at this point this now we see the use or bRout right like we check if bRout true or false if it is true
        // it means this bus is assigned to route if not it is not it is not assigned.
        // we got the route id before and save it to rout so we can work with it. 
        if(bRout) {
        cout << " " << endl;
        cout << "Route Id: " << route[rout].routeId << endl;
        cout << "Bus is goes from: " << route[rout].busStartingPoint << endl;
        cout << "Bus is goes to: " << route[rout].busDestinationPoint << endl;
        cout << "Route distance is: " << route[rout].distanceInKm << "KM" << endl;
        cout << "Assigned driver for this route is: " << route[rout].assignedDriver.driverFullName << endl;
        cout << "Assigned driver ID: " << route[rout].assignedDriver.driverId << endl;
        cout << " " << endl;
        cout << "+===================================================+" << endl;
        }
        return true;
}

// this is get driver function the same as the one before but this one is for driver right
// so it takes driver[], id, and route as an input and use them as it wants.
// it is just the same structure like don't waste my energy i am already dead
// like it is the same as before like only the variable name changes okay.
// i am not going to explain again.
bool getDriver(Driver driver[], unsigned short id, Route route[]) {
    unsigned short routDR = 0;
    bool bRoutDr = false;

    if(driver[id].isDriverDeleted) {
    	cout << " " << endl;
    	cout << "+==================================+" << endl;
        cout << "	can not show deleted driver" << endl;
        cout << "+==================================+" << endl;
        return false;
    }

    if (id >= currentDriverId || driver[id].driverId != id) {                     
    	cout << " " << endl;
    	cout << "+=================================+" << endl;
        cout << "    driver Id doesn't exist" << endl;
        cout << "+=================================+" << endl;
        return false;
    }
    	cout << " " << endl;
    	cout << "+=============driver Id " << id << "=============+" << endl;
    	cout << "Driver full name: " << driver[id].driverFullName << endl;
    	cout << "Driver Id: " << driver[id].driverId << endl;
    	cout << "Driver favorable distance: " << driver[id].driverFavorableDistance << endl;
    	cout << "driver Availability: ";
        if(driver[id].isAvailable){
            cout << "True" << endl;
        } else { 
            cout << "False" << endl; 
             for(int i = 0; i < currentRouteId; i++) {
                if(route[i].assignedDriver.driverId == driver[id].driverId){
                    routDR = i;
                    bRoutDr = true;
                    break;
                }
            }
        }
        if(bRoutDr) {
        cout << "Route Id: " << route[routDR].routeId << endl; 
        cout << "Driver drives from: " << route[routDR].busStartingPoint << endl;
        cout << "Driver drives to: " << route[routDR].busDestinationPoint << endl;
        cout << "Driver assigned Route distance is: " << route[routDR].distanceInKm << "KM" << endl;
        cout << "Assigned Bus ID for this route is: " << route[routDR].assignedBus.busId << endl;
        cout << "Assigned Bus seat capacity for this drivers: " << route[routDR].assignedBus.busSeatCapacity << endl;
        cout << "+========================================================+" << endl;
        cout << " " << endl;
        }  

        return true;
}

// This is also the same as before which gets the route as you can see it takes
// route[] and its id so so it can do its job so like it is the same as the two before okay so
// i am not going to explain again. so it is just getter.
bool getRoute(Route route[], unsigned short id) {
	 	if (id >= currentRouteId || route[id].routeId != id) {
	 		cout << "+================================+" << endl;                
            cout << "route id doesn't exist" << endl;
            cout << "+================================+" << endl;
            return false;
        }

        if(route[id].isRouteDeleted) {
        	cout << "+================================+" << endl;
            cout << "  can not show deleted route" << endl;
            cout << "+================================+" << endl;
            return false;
        }

        cout << " " << endl;
        cout << "===========route Id " << route[id].routeId << "============" << endl;
        cout << "From: " << route[id].busStartingPoint << endl;
        cout << "to: " << route[id].busDestinationPoint << endl;
        cout << "Distance: " << route[id].distanceInKm << endl;
        if(route[id].assignedBus.busId != 0 || !route[id].assignedBus.isAvailable){
            cout << "Assigned bus Id: " << route[id].assignedBus.busId << endl;
            cout << "Assigned bus seat capacity: " << route[id].assignedBus.busSeatCapacity << endl;
            cout << "Is the bus Available: False" << endl;
        } else {
            cout << "Bus is not assigned to this route" << endl;
        }

        if(route[id].assignedDriver.driverId != 0 || !route[id].assignedDriver.isAvailable) {
            cout << "Assigned Driver full name: " << route[id].assignedDriver.driverFullName << endl;
            cout << "Assigned Driver id: " << route[id].assignedDriver.driverId << endl;
            cout << "Is the driver Available: false" << endl;
        } else {
            cout << "Driver is not assigned to this route" << endl;
        }
        cout << "=============================================================" << endl;
        cout << " " << endl;
        return true;
}


// okay this function might look a little complex but it is not really let me explain.
// what this function does assign bus to a route it. so it the function takes bus[], bus id and 
// route and route id so like it uses this input to do its job so like as i said it just assign bus to route okay.
// we took this steps. 1. check - we check if the bus or route is deleted and if the bus or route is already takes.
//					   2. then it does its long checking like if statement check i don't know if i could do this with 
//						  other way like it might i am sure there is better way i don't have that much time to think it 
//						  though so i just stick with this one. so what it does is like check for the route length or distance
//						  because we assign bus to route based on the route distance and bus seat capacity, like bus seat capacity
//						  means how far they can go like ain't now way 12 seat mini bus goes like 800km so that was the logic so 
//						  is what the if statement doing.
//                        - if route distance is < 80km we assign 12 seat buses.
// 						  - if route distance is between 120km and 80km we assign 30 seat buses.
//						  - if route distance is between 180km and 120km we assign  50 seat buses.
// 						  - if route distance is between 800km and 180km we assign 80 seat buses
//						3. after we identified which category the bus fall we assign thing like like the thing u see
//						   like after the ifs like that is what i did that is all nothing else.

bool AssignBus(Bus bus[], unsigned short bc, Route route[], unsigned short routeId) {
    unsigned short busSeatCapacity = bus[bc].busSeatCapacity;
    float routeLength = route[routeId].distanceInKm;

    if(bus[bc].isBusDeleted || route[routeId].isRouteDeleted) {
    	cout << " " << endl;
    	cout << "+================================+" << endl;
        cout << "   bus or route deleted" << endl;
        cout << "+================================+" << endl;
        cout << " " << endl;
        return false;
    }

    if(!bus[bc].isAvailable) {
    	cout << " " << endl;
    	cout << "+================================+" << endl;
        cout << "    bus is already taken" << endl;
        cout << "+================================+" << endl;
        cout << " " << endl;
        return false;
    }

    if (route[routeId].assignedBus.busId != 0) {
    	cout << " " << endl;
    	cout << "+================================+" << endl;
        cout << "    Route already has a bus" << endl;
        cout << "+================================+" << endl;
        cout << " " << endl;
        return false;
    }
    
    if (routeLength <= 800 && routeLength > 180 && busSeatCapacity <= 80 && busSeatCapacity > 50) {
        route[routeId].assignedBus.busId = bus[bc].busId;
        route[routeId].assignedBus.busSeatCapacity = bus[bc].busSeatCapacity;
        route[routeId].assignedBus.isAvailable = false;
        bus[bc].isAvailable = false;
		
		cout << " " << endl;
		cout << "+=======================================+" << endl;
        cout << "  bus assigned with seat capacity of 80" << endl;
        cout << "+=======================================+" << endl;
        cout << " " << endl;
        return true;
    } else if(routeLength >= 120 && routeLength <= 180 && busSeatCapacity <= 50 && busSeatCapacity > 30) {
        route[routeId].assignedBus.busId = bus[bc].busId;
        route[routeId].assignedBus.busSeatCapacity = bus[bc].busSeatCapacity;
        route[routeId].assignedBus.isAvailable = false;
        bus[bc].isAvailable = false;

        cout << " " << endl;
        cout << "+=======================================+" << endl;
        cout << "  bus assigned with seat capacity of 50" << endl;
        cout << "+=======================================+" << endl;
        cout << " " << endl;
        return true;
    } else if(routeLength >= 80 && routeLength < 120 && busSeatCapacity <= 30 && busSeatCapacity > 12) {
        route[routeId].assignedBus.busId = bus[bc].busId;
        route[routeId].assignedBus.busSeatCapacity = bus[bc].busSeatCapacity;
        route[routeId].assignedBus.isAvailable = false;
        bus[bc].isAvailable = false;

        cout << " " << endl;
        cout << "+========================================+" << endl;
        cout << "  bus assigned with seat capacity of 30" << endl;
        cout << "+========================================+" << endl;
        cout << " " << endl;
        return true;
    } else if(routeLength < 80 && routeLength > 0 && busSeatCapacity == 12) {
        route[routeId].assignedBus.busId = bus[bc].busId;
        route[routeId].assignedBus.busSeatCapacity = bus[bc].busSeatCapacity;
        route[routeId].assignedBus.isAvailable = false;
        bus[bc].isAvailable = false;

        cout << " " << endl;
        cout << "+===========================================+" << endl;
        cout << "   bus assigned with seat capacity of 12" << endl;
        cout << "+===========================================+" << endl;
        cout << " " << endl;
        return true;
    } else {
    	cout << " " << endl;
    	cout << "+=================================================================+" << endl;
        cout << "Bus not assigned check the bus seat capacity and route length" << endl;
        cout << "+==================================================================+" << endl;
        cout << " " << endl;
        return false;
    }
}

// okay this is also similar function as the one before but for driver what we do is
// we assign driver for a route. we take driver[], driver id, route[] and route id and we use those to
// assign driver to a route. so here is the steps: 
// 				step 1. the first thing i did is to calculate result it is float as you can see right below
//						like what i did is like so my logic is like the system forces a driver to take route which is
//						5 below or 5 up from his picked distance like if he picked 50km if there is something b/n 45km to 55km
//						the system force it to take it he can tolerate 5km that is why i deducted driver favorable distance from route length
//						so it might be positive or negative right so it doesn't matter it is not the actual distance what we want is the result
//						shouldn't be more than 5 or less than -5 because that is like the range it should be -5 means like it is less than 5
//						from what he want and +5 greater by 5 from what he want so those are manageable so he gonna take that.
//				step 2. check if there is errors.
//				step 3. assign the driver if it is in its favorable or the system range.
//						so ya that is how it is made.
bool AssignDriver(Driver driver[], unsigned short dc, Route route[], unsigned short rc) {
    float driverFavorableDistance = driver[dc].driverFavorableDistance;
    float routeLength = route[rc].distanceInKm;
    float result = routeLength - driverFavorableDistance;

    if(driver[dc].isDriverDeleted || route[rc].isRouteDeleted){
    	cout << " " << endl;
    	cout << "+======================================+" << endl;
        cout << "  driver or route deleted so get out" << endl;
        cout << "+======================================+" << endl;
        cout << " " << endl;
        return false;
    }

    if(!driver[dc].isAvailable) {
    	cout << " " << endl;
    	cout << "+==========================+" << endl;
        cout << "   driver already taken" << endl;
        cout << "+==========================+" << endl;
        cout << " " << endl;
        return false;
    }


    if (route[rc].assignedDriver.driverId != 0) {
    	cout << " " << endl;
    	cout << "+=============================+" << endl;   
        cout << "  Route already has a driver" << endl;
        cout << "+=============================+" << endl;
        cout << " " << endl;
        return false;
    }

    if(result >= -5 && result <= 5) {
        route[rc].assignedDriver.driverFullName = driver[dc].driverFullName;
        route[rc].assignedDriver.driverId = driver[dc].driverId;
        route[rc].assignedDriver.driverFavorableDistance = driver[dc].driverFavorableDistance;
        route[rc].assignedDriver.isAvailable = false;
        driver[dc].isAvailable = false;

        cout << " " << endl;
        cout << "+=============================+" << endl;
        cout << "     Driver is assigned" << endl;
        cout << "+=============================+" << endl;
        cout << " " << endl;
        return true;
    } else {
    	cout << " " << endl;
    	cout << "+=========================+" << endl;
        cout << "  Driver is not assigned" << endl;
        cout << "+=========================+" << endl;
        return false;
    }
}


// again this function looks complex but nahh it is not let me explain
// so what it takes as an input is like route[], route id, bus[], and driver id that is what we need like
// route, bus and route then we can handle it because like it is matching by out own nothing is given we just
// force it like loop it through then we get what we want if we don't we tell the truth right so let me show the steps.
//	  what we did:- so we don't have bus id and driver id so what we gonna do is like try all id if they match like get
//					one id and call the assignBus function and if it succeed we got the the bus right so we do the same
//					for the driver and we make sure we got both true which mean both bus and driver assigned then we give the signal.
//			
bool MatchRoute(Route route[], unsigned short rc, Bus bus[], Driver driver[]) {
    unsigned short BusesId = 0;
    unsigned short DriversId = 0;
    // the return for bus assignment
    bool ok = false;
    // the return for driver assignment
    bool ok1 = false;

    if(route[rc].isRouteDeleted) {
    	cout << " " << endl;
    	cout << "+===========================+" << endl;
        cout << "     route is deleted" << endl;
        cout << "+===========================+" << endl;
        cout << " " << endl;
        return false;
    }

    if (route[rc].assignedBus.busId != 0 && route[rc].assignedDriver.driverId != 0) {
    	cout << " " << endl;
    	cout << "+===================================+" << endl;
        cout << "    Route already fully matched" << endl;
        cout << "+===================================+" << endl;
        cout << " " << endl;
        return true;
    }

    for(int i = 0; i < currentBusId; i++){
        if(bus[i].isAvailable) {
            BusesId = i;
            ok = AssignBus(bus, BusesId, route, rc);
            if(ok){
                cout << "Bus matched!!" << endl;
                break;
            }
        }
    }

    if(ok) {
    for(int i = 0; i < currentDriverId; i++){
        if(driver[i].isAvailable) {
            DriversId = i;
            ok1 = AssignDriver(driver, DriversId, route, rc);
            if(ok1){
                cout << "Driver matched!!" << endl;
                break;
            }
        }
    }
}

    if(ok && ok1) {
    	cout << " " << endl;
    	cout << "+============================+" << endl;
        cout << "   every thing has matched" << endl;
        cout << "+============================+" << endl;
        cout << " " << endl;
        return true;
    } else {
    	cout << " " << endl;
    	cout << "+=========================+" << endl;
        cout << "      couldn't match :(" << endl;
        cout << "+=========================+" << endl;
        return false;
    }
}

// this function does nothing but remove bus it just makes a bool false in the struct and that is it.
// it just checks some shit and like make a bool true that is it.
bool removeBus(Bus bus[], unsigned short id) {
	if (id >= currentBusId) {
		cout << " " << endl;
		cout << "+===========================+" << endl;
        cout << "   This bus doesn't exist" << endl;
        cout << "+============================+" << endl;
        cout << " " << endl;
        return false;
    }

    cout << " " << endl;
		cout << "+===========================+" << endl;
        cout << "   Bus deleted successfully" << endl;
        cout << "+============================+" << endl;
        cout << " " << endl;

    bus[id].isBusDeleted = true;
    return true;
}

// this is the same also no need to explain.
bool removeDriver(Driver driver[], unsigned short id) {
     if (id >= currentDriverId) {                
     	cout << " " << endl;
     	cout << "+=============================+" << endl;
        cout << "  This driver doesn't exist" << endl;
        cout << "+==============================+" << endl;
        cout << " " << endl;
        return false;
    }

    cout << " " << endl;
    cout << "+==================================+" << endl;
    cout << "  This driver deleted successfully" << endl;
    cout << "+==================================+" << endl;
    cout << " " << endl;

    driver[id].isDriverDeleted = true;
    return true;
}

// this is the same as before it just remove route okay!!!
bool removeRoute(Route route[], unsigned short id) {
	if (id >= currentRouteId) {                     
        cout << " " << endl;
        cout << "+==========================+" << endl;
        cout << "  This route doesn't exist" << endl;
        cout << "+===========================+" << endl;
        return false;
    }

    if(route[id].assignedBus.isAvailable){
        route[id].assignedBus.isBusDeleted = true;
    }

    if(route[id].assignedDriver.isAvailable) {
        route[id].assignedDriver.isDriverDeleted = true;
    }

    cout << " " << endl;
    cout << "+================================+" << endl;
    cout << "   Route removed successfully!" << endl;
    cout << "+================================+" << endl;
    cout << " " << endl;

    route[id].isRouteDeleted = true;
    return true;
}
/////////////////////////////////////////////////////
///				HELPER FUNCTIONS                  ///	
/////////////////////////////////////////////////////

// This function was not on the original document but i added them because i can't help my self.
// They are really important for the user experience so i need to add them.

// this one i got it from google i searched it up like it just clear the terminal every time.
// so like it is kinda cool.
void clearScreen() {
    cout << "\033[H\033[2J" << flush;
}

// this is also like i got it from google like it is kinda important for the UI
void pauseForEnter() {
    cout << "\nPress Enter to return to the menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  
    cin.get();                                            
}

// this is the authentication i wrote like so simple and stupid like very easy and simple 
// so simple like i kinda wanted to write it so i did it.
// let me explain it.
// there are two roles which is admin which have full access and user which have only view only access so that is how we do it.
bool authentication(string username, string password) {
	// this are variables we use to track and make this shi work.
	isViewOnly = false;      
    isAdmin    = false;
    isAllowed  = false;

    if (username.empty() || password.empty()) {
    	cout << " " << endl;
    	cout << "+=========================+" << endl;
    	cout << "  cant submit empty info" << endl;
    	cout << "+=========================+" << endl;
    	cout << " " << endl;
    	return false;
    }

   	// so like this is how the authetication checks we have an 2D array first i take the imputed username
   	// and check it in the view only user 2D array then if we find a match we have the user name and it is 
   	// in view only so i look in it. so how i check is like 5 means the maximum number of view only accounts allowed
   	// so we check it that much and the viewOnly[i][0] is like the i is like the row and we loop changes the row and 
   	// i check for column 0 which column 0 holds is like user name so like i can match it. yay!!!
    // checking user name in view only
    for(int i = 0; i < 5; i++){
        if(viewOnly[i][0] == username){
            isViewOnly = true;
            break;
        }
    }

    // checking username in admin
    // this is the same as the one before like what we just change the array name to where admin credential stored
    // ya nothing new.
    for(int i = 0; i < 3; i++) {
        if(admin[i][0] == username){
            isAdmin = true;
            break;
        }
    }

    // this is like if both like the admin or view only the reason i did and is like we don't know which one 
    // would fail so like lets check like if one fail and one fail it is still valid it might work so both got
    // to fail to end it right here.
    if(!isViewOnly && !isAdmin) {
    	cout << " " << endl;
        cout << "Your password or username are incorrect " << endl;
        cout << " " << endl;
        return false;
    }

    // this is where password matching starts if we are here this means the user name exists right
    // so like as i said before look for in both first we loop in the viewOnly 2D array after that
    // if it match we got the answer if not we gonna go to the admin if still we didn't find it in
    // we goona do is like call it fake.
    // so the one thing important here is like we store the password hashed and then when we check like
    // we hash it and change it to string then they are on the same state okay that is cool right i found 
    // the to_string and hashPassword function on google well i learned some thing i never knew.
    if(isViewOnly){
        for(int i = 0; i < 5; i++){
            if(viewOnly[i][1] == to_string(hashPassword(password))){
                isAllowed = true;
                break;
            }
        }
    } else if(isAdmin) {
        for(int i = 0; i < 3; i++) {
            if(admin[i][1] == to_string(hashPassword(password))){
                isAllowed = true;
                break;
            }
        }
    } else {
    	// the reason that i didn't tell which one was wrong is like it is like giving a hint so like never tell.
        cout << "your username or password are incorrect" << endl;
        return false;
    }

    return isAllowed;
}

// this function i don't even know why i added it i hope the teacher forgives me.
// i just have to add it mtsm.
// it just adds user nothing new it just assigning to 2D array nothing new so easy i can't talk more i am so tired.
bool addUser() {
    unsigned short userIn;
    string newUserName;
    string newUserPassword;
    cout << " " << endl;
    cout << "+===============================+" << endl;
    cout << "What do u want to add:" << endl;
    cout << "1. Admin user" << endl;
    cout << "2. view only user" << endl;
    cout << "+================================+" << endl;
    cin >> userIn;

    if(userIn == 1) {
        if(currentAdminRow >= 3) {
            cout << "Sorry the admin user list is full" << endl;
            return false;
        }
        cout << "Please input the new admin user name: ";
                cin >> newUserName;
        cout << "Please input new admin password: ";
            cin >> newUserPassword;

        admin[currentAdminRow][0] = newUserName;
        admin[currentAdminRow][1] = to_string(hashPassword(newUserPassword));

        cout << " " << endl;
        cout << "+===================================+" << endl;
        cout << "new admin user added" << endl;
        cout << "+===================================+" << endl;
        cout << " " << endl;
        currentAdminRow++;
        return true;
    } else if (userIn == 2){
         if(currentUserRow >= 5) {
            cout << "sorry the users list is full" << endl;
            return false;
        }
        cout << "Please input the new user name: ";
                cin >> newUserName;
        cout << "Please input new password: ";
            cin >> newUserPassword;

        viewOnly[currentUserRow][0] = newUserName;
        viewOnly[currentUserRow][1] = to_string(hashPassword(newUserPassword));

        cout << " " << endl;
        cout << "+===================================+" << endl;
        cout << "new admin user added" << endl;
        cout << "+===================================+" << endl;
        cout << " " << endl;
        currentUserRow++;
        return true;
    } else {
        cout << "please input something real don't waste your time" << endl;
        return false;
    }
    return false;
}


// this is the whole application nothing else it just so simple no more words.
void runApplication() {
    Bus buses[MAX_BUSES] = {}; 
    Driver drivers[MAX_DRIVERS] = {};
    Route routes[MAX_ROUTES] = {};

    unsigned short x;
    unsigned short inputedBusId;
    unsigned short inputedRouteId;
    unsigned short inputedDriverId;
    unsigned short inputedBusIdToDelete;
    unsigned short inputedDriverIdToDelete;
    unsigned short inputedRouetIdToDelete;
    
    string username;
    string password;
    unsigned short bruteForceCount = 0;
    bool isLoggedIn = false;
    bool isOk = false;


    while(true) {
        clearScreen();
            const char* banner = R"(
    ____                                                          
   / __ )__  _______                                              
  / __  / / / / ___/                                              
 / /_/ / /_/ (__  )                                               
/_____/\__,_/____/                                         __     
   ____ ___  ____ _____  ____ _____ _____ ___  ___  ____  / /_    
  / __ `__ \/ __ `/ __ \/ __ `/ __ `/ __ `__ \/ _ \/ __ \/ __/    
 / / / / / / /_/ / / / / /_/ / /_/ / / / / / /  __/ / / / /_      
/_/ /_/ /_/\__,_/_/ /_/\__,_/\__, /_/ /_/ /_/\___/_/ /_/\__/      
   _______  _______/ /____  /____/__                              
  / ___/ / / / ___/ __/ _ \/ __ `__ \                             
 (__  ) /_/ (__  ) /_/  __/ / / / / /                             
/____/\__, /____/\__/\___/_/ /_/ /_/                              
     /____/                                                       
)";

cout << banner;



if(!isLoggedIn) {
        cout << "Welcome to bus management system please input your username and password." << endl;
        cout << "username: ";
        getline(cin, username);
        cout << "password: ";
        getline(cin, password);

        isOk= authentication(username, password);
        if(!isOk) {
    		cout << "try again" << endl;
    		bruteForceCount++;
    		if(bruteForceCount >= 3) break;

    		cout << "\nPress Enter to try again...";
    		cin.get();          
    	continue;
		}

        isLoggedIn = true;
        bruteForceCount = 0;    
    }

    if(isOk && isViewOnly) {
        clearScreen();
    cout << "Hello! you are in view only account :(" << endl;
    cout << "what do u want to do: " << endl;
    cout << "1. get all buses" << endl;
    cout << "2. get all drivers" << endl;
    cout << "3. get all routes" << endl;
    cout << "4. get Available buses." << endl;
    cout << "5. get Available Drivers." << endl;
    cout << "6. get bus" << endl;
    cout << "7. get driver" << endl;
    cout << "8. get route" << endl;
    cout << "9. log out" << endl;
    cout << "Please Input what you want to do: ";
    cin >> x;

    clearScreen();

    switch(x) {
        case 1:
            getAllBuses(buses);
            break;
        case 2:
            getAllDrivers(drivers);
            break;
        case 3:
            getAllRoutes(routes);
            break;
        case 4:
            getAvailableBuses(buses);
            break;
        case 5:
            getAvailableDrivers(drivers);
            break;
        case 6:
            cout << "please input bus Id: ";
            cin >> inputedBusId;
            
            getBus(buses, inputedBusId, routes);
            break;
        case 7: 
            cout << "please input driver id: ";
            cin >> inputedDriverId;
            getDriver(drivers, inputedDriverId, routes);
            break;
        case 8:
            cout << "please input route id: ";
            cin >> inputedRouteId;
            getRoute(routes, inputedRouteId); 
            break;
        case 9:
        	cout << "logging out..." << endl;
            isLoggedIn = false;
            isOk       = false;
            isViewOnly = false;
            isAdmin    = false;
            isAllowed  = false;
            bruteForceCount = 0;
            break;
        default:
            cout << "meow meow" << endl;
            break;
        }
        pauseForEnter();
        bruteForceCount = 0;
    }
    
    if(isOk && isAdmin) { 
        clearScreen();
    cout << "the bus system administration" << endl;
    cout << "what do u want to do: " << endl;
    cout << "1. Add Bus" << endl;
    cout << "2. Add Driver" << endl;
    cout << "3. Add Route" << endl;
    cout << "4. Assign Bus to route" << endl;
    cout << "5. Assign Driver to route" << endl;
    cout << "6. get all buses" << endl;
    cout << "7. get all drivers" << endl;
    cout << "8. get all routes" << endl;
    cout << "9. get Available buses." << endl;
    cout << "10. get Available Drivers." << endl;
    cout << "11. get bus" << endl;
    cout << "12. get driver" << endl;
    cout << "13. get route" << endl;
    cout << "14. remove bus" << endl;
    cout << "15. remove driver" << endl;
    cout << "16. remove route" << endl;
    cout << "17. add user" << endl;
    cout << "18. logout" << endl;
    cout << "0. To exit" << endl;
    cout << "Please Input what you want to do: ";
    cin >> x;

    if(x == 0) {
        cout << "Thank you, bye!" << endl;
        break;
    }

    clearScreen();

    switch(x) {
        case 1:
            addBus(buses);
            break;
        case 2:
            addDriver(drivers);
            break;
        case 3:
            addRoute(routes);
            break;
        case 4: 
            cout << "please input bus Id: ";
            cin >> inputedBusId;
            cout << "please input route Id: ";
            cin >> inputedRouteId;

            AssignBus(buses, inputedBusId, routes, inputedRouteId);
            break;
        case 5:
            cout << "please input Driver Id: ";
            cin >> inputedDriverId;
            cout << "please input route Id: ";
            cin >> inputedRouteId;

            AssignDriver(drivers, inputedDriverId, routes, inputedRouteId);
            break;
        case 6:
            getAllBuses(buses);
            break;
        case 7:
            getAllDrivers(drivers);
            break;
        case 8:
            getAllRoutes(routes);
            break;
        case 9:
            getAvailableBuses(buses);
            break;
        case 10:
            getAvailableDrivers(drivers);
            break;
        case 11:
            cout << "please input bus Id: ";
            cin >> inputedBusId;
            
            getBus(buses, inputedBusId, routes);
            break;
        case 12: 
            cout << "please input driver id: ";
            cin >> inputedDriverId;
            getDriver(drivers, inputedDriverId, routes);
            break;
        case 13:
            cout << "please input route id: ";
            cin >> inputedRouteId;
            getRoute(routes, inputedRouteId); 
            break;
        case 14:
            cout << "please input the bus id you want to delete: ";
            cin >> inputedBusIdToDelete;
            removeBus(buses,inputedBusIdToDelete);
            break;
        case 15:
            cout << "please input the driver id you want to delete: ";
            cin >> inputedDriverIdToDelete;
            removeDriver(drivers, inputedDriverIdToDelete);
            break;
        case 16:
            cout << "please input the route id you want to remove: ";
            cin >> inputedRouetIdToDelete;
            removeRoute(routes, inputedRouetIdToDelete);
            break;
        case 17:
            addUser();
            break;
        case 18:
        	cout << "Logging out..." << endl;
            isLoggedIn = false;
            isOk       = false;
            isViewOnly = false;
            isAdmin    = false;
            isAllowed  = false;
            bruteForceCount = 0;
            break;
        default:
            cout << "meow meow" << endl;
            break;
        }
        pauseForEnter();
    }
  	}
}

// run it wit this command g++ -Wall -std=c++20 main.cpp includes/Functions.cpp -o main && ./main