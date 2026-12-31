#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <iomanip>
#include <string>
#include "Bus.h"
#include "Driver.h"

using namespace std;

class Route {
    string busStartingPoint;
    string busDestinationPoint;
    float distanceInKm;
    bool isRouteDeleted = false;

    Bus assignedBus;
    Driver assignedDriver;

public:
    Route() {}
    bool addRoute() {
    cin.ignore(); 
    cout << "please Input route starting point: ";
    getline(cin, busStartingPoint);
    cout << "Please Input route stooping point: ";
    getline(cin, busDestinationPoint);
    cout << "please Input the route distance: ";
    cin >> distanceInKm;

    ifstream in("Routes.txt");
    
    bool firstTime = true;
    if(!in) {
        cout << "table never existed creating table" << endl;
        fstream out("Routes.txt");
        if(first) {
            firstTime = false;
            continue
        }
        out << left << setfill(' ');
    out << setw(6)  << "ID"
    << setw(18) << "Start"
    << setw(18) << "Dest"
    << setw(10) << "Dist"
    << setw(10) << "Bus"
    << setw(10) << "Driver" << "\n";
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

    fstream out("Routes.txt", ios::app);

    if(!out.is_open()){
        cout << "sorry the fine didn't open" << endl;
        return false;
    }

    out << left << setfill(' ');
    
    out << setw(6)  << id
    << setw(18) << busStartingPoint
    << setw(18) << busDestinationPoint
    << setw(10) << distanceInKm
    << setw(10) << "wait"
    << setw(10) << "wait" << "\n";

    out.close();
    return true;
}
};