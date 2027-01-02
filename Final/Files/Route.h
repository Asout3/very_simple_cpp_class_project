#pragma once // the reason this is used is because it doesn't compile because
             // the files '#includes "files"' copies and paste so we got to fix
             // it.
#include "Bus.h"
#include "Driver.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

class Route {
  string busStartingPoint;
  string busDestinationPoint;
  float distanceInKm;

  Bus assignedBus;
  Driver assignedDriver;

public:
  Route() {}
  bool addRoute() {
    cin.ignore();
    cout << "please Input route starting point use underscore _ for space: ";
    cin >> busStartingPoint;
    cout << "Please Input route stooping point use underscore _ for space: ";
    cin >> busDestinationPoint;
    cout << "please Input the route distance: ";
    cin >> distanceInKm;

    ifstream in("Routes.txt");

    if (!in) {
      cout << "table never existed creating table" << endl;
      fstream out("Routes.txt", ios::app);
      out << left << setfill(' ');
      out << setw(6) << "ID" << setw(18) << "Start" << setw(18) << "Dest"
          << setw(10) << "Dist" << "\n";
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

    fstream out("Routes.txt", ios::app);

    if (!out.is_open()) {
      cout << "sorry the fine didn't open" << endl;
      return false;
    }

    out << left << setfill(' ');

    out << setw(6) << id << setw(18) << busStartingPoint << setw(18)
        << busDestinationPoint << setw(10) << distanceInKm << "\n";

    out.close();
    return true;
  }

  void getRoute(unsigned short _id) {
    ifstream in("Routes.txt");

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
      string busSPoint = "";
      string busDPoint = "";
      unsigned short Dis = 0;

      if (!(getRow >> tempId)) {
        cout << "something went wrong reading a row, skipping" << endl;
        cout << "from the if: " << tempId << endl;
        continue;
      } 

      cout << "out side " << tempId << endl;
      cout << tempId << endl;
      cout << _id << endl;

      if (tempId != _id) {
        cout << "cout didn't match id: " << tempId << "with main id: " << _id << endl;
        cout << "trying again" << endl;
        continue;
      }

      if (!(getRow >> busSPoint)){
        cout << "smt wront with the busSPoint" << endl;
        continue;
      } else if (!(getRow >> busDPoint)) {
        cout << "smt wrong with the bus d point" << endl;
        continue;
      } else if (!(getRow >> Dis)) {
        cout << "smt wrong with the dist" << endl;
        continue;
      } else {
        cout << "meow" << endl;
      }

      found = true;
      cout << left << setfill(' ');
      cout << setw(6) << "ID" << setw(18) << "Start" << setw(18) << "Dest"
          << setw(10) << "Dist" << "\n";
      cout << setw(6) << _id << setw(18) << busSPoint << setw(18) << busDPoint << setw(10) << Dis << endl;
    }
    if(!found) cout << "couldn't find the id" << endl;
  }

};