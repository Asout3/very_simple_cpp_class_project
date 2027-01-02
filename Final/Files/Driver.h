#pragma once
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

class Driver {
  string driverFullName;
  unsigned short driverId;
  float driverFavorableDistance;
  bool isAvailable;

public:
  Driver() {}
  bool addDriver() {
    cin.ignore();
    cout << "Please enter the driver full name: ";
    getline(cin, driverFullName);
    cout << "please enter the driver favorable distance: ";
    cin >> driverFavorableDistance;

    if (driverFavorableDistance > 800 || driverFavorableDistance < 20) {
      cout << "There is a problem in the favorable distance it is either to "
              "large or too small"
           << endl;
      return false;
    }

    ifstream in("Drivers.txt");

    if (!in) {
      cout << "table never existed creating table" << endl;
      fstream out("Drivers.txt", ios::app);
      out << left << setfill(' ');
      out << setw(15) << "id" << setw(25) << "full name" << setw(15)
          << "fav distance" << setw(28) << "driver availbility" << "\n";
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

    fstream out("Drivers.txt", ios::app);

    if (!out.is_open()) {
      cout << "sorry the fine didn't open" << endl;
      return false;
    }

    out << left << setfill(' ');

    out << setw(15) << id << setw(25) << driverFullName << setw(15)
        << driverFavorableDistance << setw(28) << isAvailable << "\n";

    out.close();
    return true;
  }

  void getDriver(unsigned short _id) {
    ifstream in("Drivers.txt");

    string line;
    bool first = true;
    bool found = false;
    while (getline(in, line)) {
      if (first) {
        first = false;
        continue;
      }

      istringstream getRow(line);
      unsigned short tempId = 0;
      string firstName = "";
      string lastName = "";
      unsigned short favDis = 0;

      if (!(getRow >> tempId) || !(getRow >> firstName) ||
          !(getRow >> lastName) || !(getRow >> favDis)) {
        cout << "something went wrong reading a row, skipping" << endl;
        continue;
      }
      if (tempId != _id) {
        cout << "cout didn't match" << endl;
        continue;
      }

      found = true;
      string fullName = firstName + " " + lastName;
      cout << left << setfill(' ');
      cout << setw(15) << "id" << setw(25) << "full name" << setw(15)
           << "fav distance" << endl;
      cout << setw(15) << _id << setw(25) << fullName << setw(15) << favDis
           << endl;
    }
    if (!found)
      cout << "couldn't find the id" << endl;
  }

  void getAllDrivers() {
    ifstream in("Drivers.txt");

    if (!in) {
      cout << "file couldn't read" << endl;
    }

    bool firstl = true;
    if (firstl) {
      cout << left << setfill(' ');
      cout << setw(15) << "id" << setw(25) << "full name" << setw(15)
           << "fav distance" << endl;
      firstl = false;
    }
    string line;
    bool first = true;
    while (getline(in, line)) {
      if (first) {
        first = false;
        continue;
      }
      istringstream getRow(line);
      unsigned short tempId = 0;
      string firstName = "";
      string lastName = "";
      unsigned short favDis = 0;

      if (!(getRow >> tempId) || !(getRow >> firstName) ||
          !(getRow >> lastName) || !(getRow >> favDis)) {
        cout << "something went wrong reading a row, skipping" << endl;
        continue;
      }

      string fullName = firstName + " " + lastName;
      cout << left << setfill(' ');
      cout << setw(15) << tempId << setw(25) << fullName << setw(15) << favDis
           << endl;
    }
  }

  void removeDriver(unsigned short _id) {
    ifstream in("Drivers.txt");
    if (!in) {
      cout << "sorry the diriver table doesn't exist." << endl;
      return;
    }

    vector<string> kept;
    string line = "";
    bool found = false;
    bool first = true;
    while (getline(in, line)) {
      if (first) {
        first = false;
        cout << "copying first line" << endl;
        kept.push_back(line);
        continue;
      }

      istringstream getRow(line);
      unsigned short tempId = 0;
      string firstName = "";
      string lastName = "";
      unsigned short favDis = 0;

      if (!(getRow >> tempId) || !(getRow >> firstName) ||
          !(getRow >> lastName) || !(getRow >> favDis)) {
        cout << "something went wrong reading a row" << endl;
        kept.push_back(line);
      }

      if (tempId == _id) {
        found = true;
        continue;
      }

      kept.push_back(line);
    }
    in.close();

    if (!found) {
      cout << "id not found" << endl;
      return;
    }

    ofstream out("Drivers.txt", ios::trunc);
    for (size_t i = 0; i < kept.size(); i++) {
      out << kept[i] << '\n';
      cout << "lets see: " << kept[i] << '\n';
    }

    cout << "bus " << _id << " removed\n";
  }
};