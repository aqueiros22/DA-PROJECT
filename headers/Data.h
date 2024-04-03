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
#include <unordered_map>
#include <map>
#include "City.h"
#include "Reservoir.h"
#include "Stations.h"
#include "Pipe.h"
#define PIPES "../../csv/Pipes.csv"
#define STATIONS "../../csv/Stations.csv"
#define CITIES "../../csv/Cities.csv"
#define RESERVOIRS "../../csv/Reservoir.csv"
using namespace std;

class Data {
private:
    Graph<string>* pipes_G;
    static bool string_to_bool(const std::string& str);
    unordered_map<string, City*> cities_;
    unordered_map<string, Reservoir*> reservoirs_;
    unordered_map<string, Stations*> stations_;
    unordered_multimap<string, Pipe*> pipes_;
public:
    Data();
    void read_pipes();
    void read_stations();
    void read_reservoirs();
    void read_cities();

    unordered_map<string, City*> getCities();
    unordered_map<string, Reservoir*> getReservoirs();
    unordered_map<string, Stations*> getStations();
    unordered_multimap<string, Pipe *> getPipes();
    Graph<string>* getGraph();


    void testAndVisit(std::queue< Vertex<string>*> &q, Edge<string> *e, Vertex<string> *w, double residual);
    bool findAugmentingPath(Graph<string> *g, Vertex<string> *s, Vertex<string> *t);
    double findMinResidualAlongPath(Vertex<string> *s, Vertex<string> *t);
    void augmentFlowAlongPath(Vertex<string> *s, Vertex<string> *t, double f);
    double edmondsKarpMaxFlow(Graph<string> *g, string target);
    void maxFlowToAllCities(Graph<string> *g);
    std::map<string, double> checkWaterSupply();
    void balanceLoad();
    std::map<string, double> removeReservoirAndCheckSupply(string reservoirCode);
    std::map<string, double> removeStationAndCheckSupply(string stationCode);
    std::map<string, double> rupturePipelineAndCheckSupply(std::vector<std::pair<string, string>> pipesToRupture);
    void reset();
};


#endif //PROJETO_DATA_H
