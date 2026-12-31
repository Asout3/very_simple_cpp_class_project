#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <iomanip>
#include <string>

using namespace std;

class Driver {
    string driverFullName;
    unsigned short driverId;
    float driverFavorableDistance;
    bool isAvailable;
    bool isDriverDeleted = false;

public:
    Driver() {}
    bool addDriver() {
     cin.ignore();    
    cout << "Please enter the driver full name: ";
    getline(cin, driverFullName);
    cout << "please enter the driver favorable distance: ";
    cin >> driverFavorableDistance;

    if(driverFavorableDistance > 800 || driverFavorableDistance < 20){
        cout << "There is a problem in the favorable distance it is either to large or too small" << endl;
        return false;
    }

    ifstream in("Drivers.txt");
    
    if(!in) {
        cout << "table never existed creating table" << endl;
        fstream out("Drivers.txt", ios::app);
        out << left << setfill(' ');
        out << setw(20) << "Driver id"
            << setw(30) << "Driver full name"
            << setw(20) << "favorable distance"
            << setw(38) << "driver availbility" << "\n";      
        out.close();          
    }

    string line;
    int id = 0;
    bool first = true;
    while(getline(in, line)){
        if(first) {
            first = false;
            continue;
        }
        istringstream busId(line);
        int tempId;
        if(!(busId >> tempId)){
            cout << "something went wrong reading a row, skipping" << endl;
            continue;
        }
        id = tempId;            
    }   

    id++;
    isAvailable = true;

    fstream out("Drivers.txt", ios::app);

    if(!out.is_open()){
        cout << "sorry the fine didn't open" << endl;
        return false;
    }

    out << left << setfill(' ');
    
    out << setw(20) << id << setw(30) << driverFullName << setw(20) << driverFavorableDistance << setw(38) << isAvailable << "\n";

    out.close();
    return true;
}
};