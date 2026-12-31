#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <iomanip>
#include "Bus.h"
#include "Driver.h"
#include "Route.h"

using namespace std;

class helper {
    bool isViewOnly = false;      
    bool isAdmin    = false;
    bool isAllowed  = false;

public: 
size_t hashPassword(const string& password) {
      return std::hash<string>{}(password);
    }

void clearScreen() {
    cout << "\033[H\033[2J" << flush;
}

void pauseForEnter() {
    cout << "\nPress Enter to return to the menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  
    cin.get();                                            
}

bool authentication(string username, string password) {
     isViewOnly = false;      
     isAdmin    = false;
     isAllowed  = false;

    ifstream in("authenticationTable.txt");

    if(!in){
        cout << "it doesn't read" << endl;
        return false;
    }

    string uname = "";
    string pass = "";
    char privilages = 'e';

    string line;
    while(getline(in, line)){
            istringstream readrow(line);
            string uname;
            string pass;
            char privilages;

            if(!(readrow >> uname) || !(readrow >> pass) || !(readrow >> privilages)){
                cout << "something went wrong while reading from stream and saving to the stream" << endl;
                continue;
            }

            if(uname == username && pass == to_string(hashPassword(password))) {
                    if(privilages == 'A'){
                        isAdmin = true;
                    } else {
                        isViewOnly = true;
                    }
                    isAllowed = true;
                    break;                             
            }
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

        // add shist to limit how many admin or view only

        cout << "enter username: ";
           cin >> newUserName;
           cout << "enter password: ";
           cin >> newUserPassword;

           ifstream in("authenticationTable.txt");

           if(!in) {
            cout << "table never existed" << endl;
           }

           string line;
           while(getline(in, line)){
            istringstream getusername(line);
            string uname;

             if(!(getusername >> uname)){
                    cout << "something went wrong while reading from stream and saving to the stream" << endl;
                    continue;
                }

            if(uname == newUserName) {
                cout << "username already exist" << endl;
                return false;
            }
           }

           fstream out("authenticationTable.txt", ios::app);

           if(!out.is_open()){
            cout << "sorry the fine didn't open" << endl;
            return false;
           }

           out << left << setfill(' ');

           out << setw(20) << newUserName << setw(40) << hashPassword(newUserPassword) << setw(20) << 'A' << "\n";
           out.close(); 
           cout << " " << endl;
        cout << "+===================================+" << endl;
        cout << "new Admin user added" << endl;
        cout << "+===================================+" << endl;
        cout << " " << endl;      
           return true;
    } else if (userIn == 2){
         cout << "enter username: ";
           cin >> newUserName;
           cout << "enter password: ";
           cin >> newUserPassword;

           ifstream in("authenticationTable.txt");

           if(!in) {
            cout << "table never existed" << endl;
           }

           string line;
           while(getline(in, line)){
            istringstream getusername(line);
            string uname;

             if(!(getusername >> uname)){
                    cout << "something went wrong while reading from stream and saving to the stream" << endl;
                    continue;
                }

            if(uname == newUserName) {
                cout << "username already exist" << endl;
                return false;
            }
           }

           fstream out("authenticationTable.txt", ios::app);

           if(!out.is_open()){
            cout << "sorry the fine didn't open" << endl;
            return false;
           }

           out << left << setfill(' ');

           out << setw(20) << newUserName << setw(40) << hashPassword(newUserPassword) << setw(20) << 'V' << "\n";
           out.close();  

        cout << " " << endl;
        cout << "+===================================+" << endl;
        cout << "new view only user added" << endl;
        cout << "+===================================+" << endl;
        cout << " " << endl;
        return true;
    } else {
        cout << "please input something real don't waste your time" << endl;
        return false;
    }
    return false;
}

void runApplication() {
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
            //getAllBuses(buses);
            break;
        case 2:
            //getAllDrivers(drivers);
            break;
        case 3:
            //getAllRoutes(routes);
            break;
        case 4:
            //getAvailableBuses(buses);
            break;
        case 5:
            //getAvailableDrivers(drivers);
            break;
        case 6:
            //cout << "please input bus Id: ";
            //cin >> inputedBusId;
            
            //getBus(buses, inputedBusId, routes);
            break;
        case 7: 
            //cout << "please input driver id: ";
            //cin >> inputedDriverId;
            //getDriver(drivers, inputedDriverId, routes);
            break;
        case 8:
            //cout << "please input route id: ";
            //cin >> inputedRouteId;
            //getRoute(routes, inputedRouteId); 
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
            {
            Bus b;
            b.addBus();
            break;
            }
        case 2:
            {
            Driver d;
            d.addDriver();
            break;
            }
        case 3:{
              Route r;
              r.addRoute();
              break;
            }
           
        case 4: 
            //cout << "please input bus Id: ";
            //cin >> inputedBusId;
            //cout << "please input route Id: ";
            //cin >> inputedRouteId;

            //AssignBus(buses, inputedBusId, routes, inputedRouteId);
            break;
        case 5:
            //cout << "please input Driver Id: ";
            //cin >> inputedDriverId;
            //cout << "please input route Id: ";
            //cin >> inputedRouteId;

            //AssignDriver(drivers, inputedDriverId, routes, inputedRouteId);
            break;
        case 6:
            //getAllBuses(buses);
            break;
        case 7:
            //getAllDrivers(drivers);
            break;
        case 8:
            //getAllRoutes(routes);
            break;
        case 9:
            //getAvailableBuses(buses);
            break;
        case 10:
            //getAvailableDrivers(drivers);
            break;
        case 11:
            //cout << "please input bus Id: ";
            //cin >> inputedBusId;
            
            //getBus(buses, inputedBusId, routes);
            break;
        case 12: 
            //cout << "please input driver id: ";
            //cin >> inputedDriverId;
            //getDriver(drivers, inputedDriverId, routes);
            break;
        case 13:
            //cout << "please input route id: ";
            //cin >> inputedRouteId;
            //getRoute(routes, inputedRouteId); 
            break;
        case 14:
            //cout << "please input the bus id you want to delete: ";
            //cin >> inputedBusIdToDelete;
            //removeBus(buses,inputedBusIdToDelete);
            break;
        case 15:
            //cout << "please input the driver id you want to delete: ";
            //cin >> inputedDriverIdToDelete;
            //removeDriver(drivers, inputedDriverIdToDelete);
            break;
        case 16:
            //cout << "please input the route id you want to remove: ";
            //cin >> inputedRouetIdToDelete;
            //removeRoute(routes, inputedRouetIdToDelete);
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
};