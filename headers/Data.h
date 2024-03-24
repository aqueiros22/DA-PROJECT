//
// Created by aqueiros_22 on 04-03-2024.
//

#ifndef PROJETO_DATA_H
#define PROJETO_DATA_H
#include <string>
#include "Graph.h"
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_set>
#include <algorithm>
#include <limits>
#define PIPES "../Project1DataSetSmall/Pipes_Madeira.csv"
#define STATIONS "../Project1DataSetSmall/Stations_Madeira.csv"
#define CITIES "../Project1DataSetSmall/Cities_Madeira.csv"
#define RESERVOIRS "../Project1DataSetSmall/Reservoirs_Madeira.csv"
using namespace std;

class Data {
private:
    Graph<string>* pipes_G;
    static bool string_to_bool(const std::string& str);
public:
    Data();
    void read_pipes();
    void read_stations();
    void read_reservoirs();
    void read_cities();
    void printGraph();



};


#endif //PROJETO_DATA_H
