//
// Created by aqueiros_22 on 04-03-2024.
//

#ifndef PROJETO_DATA_H
#define PROJETO_DATA_H
#include <string>
#include "Graph.h"

using namespace std;

class Data {
private:
    Graph<string>* pipes_G;
public:
    Data();
    void read_pipes();
    void read_stations();
    void read_reservoirs();
    void read_cities();



};


#endif //PROJETO_DATA_H
