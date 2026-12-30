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
	bool addBus() {
    cout << "please enter bus seat capacity: ";
    cin >> busSeatCapacity;

    ifstream in("buses.txt");
	
	if(!in) {
    	cout << "table never existed" << endl;
    	return false;                
	}

	string line;
	int id = 0;
	while(getline(in, line)){
    	istringstream busId(line);
    	int tempId;
    	if(!(busId >> tempId)){
        	cout << "something went wrong reading a row, skipping" << endl;
        	continue;
    	}
    	id = tempId;            // overwrite → last valid row wins
	}
	cout << "last id: " << id << endl;

    //check if the bus seats are unrealistic
    if(busSeatCapacity > 80 || busSeatCapacity < 12) {
        cout << "Check the bus seat capacity take a look at it again." << endl;
        return false;
    }

    id++;
   	isAvailable = true;

    fstream out("buses.txt", ios::app);

    if(!out.is_open()){
        cout << "sorry the fine didn't open" << endl;
        return false;
    }

    out << left << setfill(' ');
    
    out << setw(20) << id << setw(20) << busSeatCapacity << setw(20) << isAvailable << setw(20) << isBusDeleted << "\n";

    out.close();
    return true;
}

    // cout << " " << endl;
    // cout << "+=====Bus saved successful=====+" << endl;
    // cout << "Bus Id: " << bus[currentBusId].busId << endl;
    // cout << "Bus seat capacity: " << bus[currentBusId].busSeatCapacity << endl;
    // cout << "Bus Availability: ";
    // if(isAvailable) cout << "True" << endl;
    // else cout << "False" << endl;
    // cout << "+==============================+" << endl;
};