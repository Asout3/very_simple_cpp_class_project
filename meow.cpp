#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <iomanip>

using namespace std;

size_t hashPassword(const string& password) {
      return std::hash<string>{}(password);
    }

int main() {
    unsigned short in = 0;
    string username = "";
    string password = "";
    do{
        cout << "what do u want to do login or add user: " << endl;
        cout << "1. add user" << endl;
        cout << "2. log into the system" << endl;
        cout << "input the number of your pick: ";
        cin >> in;
        if(in == 1) {
           cout << "enter username: ";
           cin >> username;
           cout << "enter password: ";
           cin >> password;

           ifstream in("Files/table.txt");

           if(!in) {
            cout << "table never existed" << endl;
            continue;
           }

           string line;

           while(getline(in, line)){
            istringstream getusername(line);
            string uname;

             if(!(getusername >> uname)){
                    cout << "something went wrong while reading from stream and saving to the stream" << endl;
                    continue;
                }

            if(uname == username) {
                cout << "username already exist" << endl;
                return 1;
            }
           }

           fstream out("Files/table.txt", ios::app);

           if(!out.is_open()){
            cout << "sorry the fine didn't open" << endl;
            return 1;
           }

           out << left << setfill(' ');

           out << setw(20) << username << setw(40) << hashPassword(password) << setw(20) << 'A' << "\n";
           out.close();
           break;

        } else if (in == 2) {
            bool found = false;
            cout << "username: ";
            cin >> username;
            cout << "password: ";
            cin >> password;

            ifstream in("Files/table.txt");

            if(!in){
                cout << "it doesn't read" << endl;
                return 1;
            }

            string uname = "";
            string pass = "";

            string line;
            while(getline(in, line)){
                istringstream readrow(line);
                string uname;
                string pass;

                if(!(readrow >> uname) || !(readrow >> pass)){
                    cout << "something went wrong while reading from stream and saving to the stream" << endl;
                    continue;
                }

                 if(uname == username && pass == to_string(hashPassword(password))) {
                    found = true;
                    break;                             
                }
            }

            if(found) {
                cout << "you are logged int meow" << endl;
                break;
            } else {
                cout << "username or password incorrect" << endl;
            }
        }
    } while(in == 1 || in == 2);

    return 0;
}