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
/**
 * @brief Class that represents the data of the program, stores and processes all the data from the csv files
 */
class Data {
private:
    /*+ @brief A pointer to a graph data structure that represents the network of pipes. The graph contains vertices representing reservoirs, pumping stations and cities, and edges that represents the pipes */
    Graph<string>* pipes_G;
    /** @brief A hash map that stores city objects using their names as keys.
   * @details Time complexity - O(1) for access
   * */
    unordered_map<string, City*> cities_;
    /** @brief A hash map that stores reservoirs objects using their names as keys.
   * @details Time complexity - O(1) for access
   * */
    unordered_map<string, Reservoir*> reservoirs_;
    /** @brief A hash map that stores stations objects using their names as keys.
   * @details Time complexity - O(1) for access
   * */
    unordered_map<string, Stations*> stations_;
    /** @brief A hash map that stores pipes objects using their names as keys.
   * @details Time complexity - O(1) for access
   * */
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


    void testAndVisit(queue< Vertex<string>*> &q, Edge<string> *e, Vertex<string> *w, double residual);
    bool findAugmentingPath(Graph<string> *g, Vertex<string> *s, Vertex<string> *t);
    double findMinResidualAlongPath(Vertex<string> *s, Vertex<string> *t);
    void augmentFlowAlongPath(Vertex<string> *s, Vertex<string> *t, double f);
    void edmondsKarpMaxFlow(Graph<string> *g, string source, string target);
    void createSuperSourceandSink(Graph<string> *g);
    void destroySuperSourceandSink(Graph<string> *g);
    std::map<string, double> getMaxFlowForEachCity();
    map<string, double> checkWaterSupply();
    void printMaxFlowForEachCity();
    void getStats();
    void balanceLoad();
    pair<double, pair<double, double>> calculateMetrics();
    map<string, pair<double, double>> removeReservoirAndCheckSupply(string reservoirCode);
    map<string, pair<double, double>> removeStationAndCheckSupply(string stationCode);
    map<string, pair<double, double>> rupturePipelineAndCheckSupply(vector<pair<string, string>> pipesToRupture);
    void reset();

    void run();
};


#endif //PROJETO_DATA_H
