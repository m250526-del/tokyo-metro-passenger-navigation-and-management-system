#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

void LoadStations(string FilePath) {

        ifstream file(FilePath);
        
        if (!file.is_open()) {
            cout << "File could not found...\n";
            return;
        }

        string row;

        while (getline(file, row)) {

            stringstream ss(row);

            string code, name;
            int num;

            getline(ss, code, ',');
            ss >> num; 


            if (num < 10) code += '0';

            code += to_string(num);

            ss.ignore();
            getline(ss, name);

            cout << code << " " << name << endl;

        }
        
        
    }

int main() {
    LoadStations("./tokyo-metro-data-master/data/stations_eng.csv");
}


