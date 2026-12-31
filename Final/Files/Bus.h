#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <iomanip>
#include <string>

using namespace std;

class Bus {
    string busId;
    unsigned short busSeatCapacity;
    bool isAvailable;
    bool isBusDeleted = false;

public:

    Bus() {}
    bool addBus() {
    cout << "please enter bus seat capacity: ";
    cin >> busSeatCapacity;

     if(busSeatCapacity > 80 || busSeatCapacity < 12) {
        cout << "Check the bus seat capacity take a look at it again." << endl;
        return false;
    }

    ifstream in("buses.txt");
    
    if(!in) {
        cout << "table never existed creating table" << endl;
        fstream out("buses.txt", ios::app);
        out << left << setfill(' ');
        out << setw(20) << "Id" << setw(20) << "bus Seat Capacity" << setw(20) << "isAvailable" << "\n";      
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

    fstream out("buses.txt", ios::app);

    if(!out.is_open()){
        cout << "sorry the fine didn't open" << endl;
        return false;
    }

    out << left << setfill(' ');
    
    out << setw(20) << id << setw(20) << busSeatCapacity << setw(20) << isAvailable << "\n";

    out.close();
    return true;
    }

    bool AssignBus() {
        
    }
};