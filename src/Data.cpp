//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Data.h"

Data::Data(){
    pipes_G = new Graph<string>();
    read_pipes();
    read_stations();
    read_reservoirs();
    read_cities();
}

void Data::read_cities() {
    int id, demand, population;
    string city, code;
    ifstream input(CITIES);
    if (input.is_open()) {
        string line;
        getline(input, line);
        while (getline(input, line)) {
            stringstream iss(line);
            string token;
            getline(iss, city, ',');
            string idstr;
            getline(iss, idstr, ',');
            id = stoi(idstr);
            getline(iss, code, ',');
            string demandstr;
            getline(iss, demandstr, ',');
            demand = stoi(demandstr);
            string populationstr;
            getline(iss, populationstr, ',');
            population = stoi(populationstr);
        }
    } else {
        cout << "Could not open the file\n";
    }
}
bool Data::string_to_bool(const std::string& str) {
    return str == "true" || str == "1";
}

void Data::read_pipes() {
    int capacity;
    bool direction;
    string servicep_a, servicep_b;
    ifstream input(PIPES);
    if (input.is_open()) {
        string line;
        getline(input, line);
        while (getline(input, line)) {
            stringstream iss(line);
            string token;
            getline(iss, servicep_a, ',');
            getline(iss, servicep_b, ',');
            string capacitystr;
            getline(iss, capacitystr, ',');
            capacity = stoi(capacitystr);
            string directionstr;
            getline(iss, directionstr, ',');
            direction = string_to_bool(directionstr);
        }
    } else {
        cout << "Could not open the file\n";
    }

}

void Data::read_reservoirs() {
    int id;
    string reservoir, municipality, code, maxDelivery;
    ifstream input(RESERVOIRS);
    if (input.is_open()) {
        string line;
        getline(input, line);
        while (getline(input, line)) {
            stringstream iss(line);
            string token;
            getline(iss, reservoir, ',');
            getline(iss, municipality, ',');
            string idstr;
            getline(iss, idstr, ',');
            id = stoi(idstr);
            getline(iss, code, ',');
            getline(iss, maxDelivery, ',');
        }
    } else {
        cout << "Could not open the file\n";
    }
}

void Data::read_stations() {
    int id;
    string code;
    ifstream input(STATIONS);
    if (input.is_open()) {
        string line;
        getline(input, line);
        while (getline(input, line)) {
            stringstream iss(line);
            string token;
            string idstr;
            getline(iss, idstr, ',');
            id = stoi(idstr);
            getline(iss, code, ',');
        }
    } else {
        cout << "Could not open the file\n";
    }
}