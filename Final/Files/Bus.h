#pragma once
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class Bus {
  string busId;
  unsigned short busSeatCapacity;
  bool isAvailable;

public:
  Bus() {}
  bool addBus() {
    cout << "please enter bus seat capacity: ";
    cin >> busSeatCapacity;

    if (busSeatCapacity > 80 || busSeatCapacity < 12) {
      cout << "Check the bus seat capacity take a look at it again." << endl;
      return false;
    }

    ifstream in("buses.txt");

    if (!in) {
      cout << "table never existed creating table" << endl;
      fstream out("buses.txt", ios::app);
      out << left << setfill(' ');
      out << setw(20) << "Id" << setw(20) << "bus Seat Capacity" << setw(20)
          << "isAvailable" << "\n";
      out.close();
    }

    string line;
    int id = 0;
    bool first = true;
    while (getline(in, line)) {
      if (first) {
        first = false;
        continue;
      }
      istringstream busId(line);
      int tempId;
      if (!(busId >> tempId)) {
        cout << "something went wrong reading a row, skipping" << endl;
        continue;
      }
      id = tempId;
    }

    id++;
    isAvailable = true;

    fstream out("buses.txt", ios::app);

    if (!out.is_open()) {
      cout << "sorry the fine didn't open" << endl;
      return false;
    }

    out << left << setfill(' ');

    out << setw(20) << id << setw(20) << busSeatCapacity << setw(20)
        << isAvailable << "\n";

    out.close();
    return true;
  }

  //////////////////////////////////////////////////////
  ///////    please clean up the code /////////////////
  ///// like you didn't check the in respose ////////
  /// like you didn't put the !in check okay ////////
  ////////////////////////////////////////////////////

  unsigned short getBusSeatCapacity(unsigned short _id) {
    ifstream in("buses.txt");

    string line;
    bool first = true;
    while (getline(in, line)) {

      if (first) {
        first = false;
        continue;
      }

      istringstream getRow(line);
      unsigned short tempId;
      unsigned short seatCapacity = 0;

      if (!(getRow >> tempId)) {
        cout << "something went wrong reading a row, skipping" << endl;
        continue;
      }

      // how the fuck does this work this shows the power of istringstream like
      // wasn't it supposed to save the id but it still work this is a todo
      // study case
      if (!(getRow >> seatCapacity)) {
        cout << "something went wrong reading a row, skipping" << endl;
        continue;
      }

      if (tempId == _id) {
        cout << "Bus seat capacity is: " << seatCapacity << endl;
        return seatCapacity;
      }
    }

    cout << "couldn't find the id" << endl;
    return 0;
  }

  void getAllBuses() {
    ifstream in("buses.txt");

    if (!in) {
      cout << "file couldn't read" << endl;
    }

    bool first = true;
    if (first) {
      cout << left << setfill(' ');
      cout << setw(20) << "Id" << setw(20) << "bus Seat Capacity" << endl;
      first = false;
    }

    string line;
    unsigned short busId = 0;
    unsigned short busSeatCapacity = 0;
    while (getline(in, line)) {
      istringstream row(line);

      if (!(row >> busId)) {
        // cout << "malformed cap skipping!" << endl;
        continue;
      } else {
        cout << left << setfill(' ');
        cout << setw(20) << busId << setw(20);
      }
      if (!(row >> busSeatCapacity)) {
        // cout << "malformed seat skipping!" << endl;
        continue;
      } else {
        cout << busSeatCapacity << "\n";
      }
    }
  }

  void getBus(unsigned short _id) {
    ifstream in("buses.txt");

    if (!in) {
      cout << "file couldn't read" << endl;
    }

    bool first = true;
    bool found = false;
    if (first) {
      first = false;
    }

    string line;
    unsigned short tempId = 0;
    unsigned short busSeatCapacity = 0;
    while (getline(in, line)) {
      istringstream row(line);
      if (first)
        continue;
      if (!(row >> tempId) || !(row >> busSeatCapacity)) {
        cout << "searching" << endl;
        continue;
      }
      if (tempId != _id) {
        cout << "doesn't match skiiping" << endl;
        continue;
      }
      found = true;
      cout << left << setfill(' ');
      cout << setw(20) << "Id" << setw(20) << "bus Seat Capacity" << endl;
      cout << setw(20) << _id << setw(20) << busSeatCapacity << endl;
    }
    if (!found) {
      cout << "bus Id Counldn't be found" << endl;
    }
  }

  bool removeBus(unsigned short _id) {
    // STEP 1: open the file for reading
    ifstream in("buses.txt");
    if (!in) {
      cout << "buses.txt not found\n";
      return false;
    }

    // STEP 2: read every line, keep the ones we want
    vector<string> kept;
    string line;
    bool isFirstLine = true;
    bool found = false;

    while (getline(in, line)) {
      // always keep the header (first line)
      if (isFirstLine) {
        isFirstLine = false;
        cout << "coppying the first line: " << line << endl;
        kept.push_back(line);
      } else {
        // try to read the id from this line
        istringstream row(line);
        unsigned short tempId = 0;

        if (row >> tempId) {
          // we got an id — is it the one to delete?
          if (tempId == _id) {
            found = true; // don't push it → this deletes the row
          } else {
            cout << "the ids which doesn't match: " << line << endl;
            kept.push_back(line); // not the one → keep it
          }
        } else {
          kept.push_back(line); // weird line → keep it, don't lose data
          cout << "mal formed shit" << line << endl;
        }
      }
    }
    in.close();

    // STEP 3: if we never found the id, stop here (file untouched)
    if (found == false) {
      cout << "id " << _id << " not found\n";
      return false;
    }
    // STEP 4: rewrite the file with only the kept lines
    ofstream out("buses.txt", ios::trunc);
    for (size_t i = 0; i < kept.size(); i++) {
      out << kept[i] << '\n';
      cout << "lets see: " << kept[i] << '\n';
    }

    cout << "bus " << _id << " removed\n";
    return true;
  }
};