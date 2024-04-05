//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Data.h"
#include <cctype>
#include <locale>
#include <map>
#include <valarray>
#include <set>
/**
 * @brief Constructor for the Data class that initializes an object with the pipes graph.
 * @details Time complexity - O(n), where n is the number of entries of the csv files.
 */
Data::Data(){
    pipes_G = new Graph<string>();
    read_stations();
    read_reservoirs();
    read_cities();
    read_pipes();
}

/**
 * @brief Function used for remove some blank spaces in the data.
 * @details Time complexity - O(1)
 */
inline std::string ltrim(std::string s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));
    return s;
}
/**
 * @brief Function used for remove some blank spaces in the data.
 * @details Time complexity - O(1)
 */
inline std::string rtrim(std::string s) {
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base(), s.end());
    return s;
}
/**
 * @brief Function used for remove some blank spaces in the data.
 * @details Time complexity - O(1)
 */
inline std::string trim(std::string s) {
    return ltrim(rtrim(s));
}
/**
 * @brief Function used for read the cities from the csv file and populate the relevant data structures.
 * @details Time complexity - O(n), where n is the number of entries of the Cities.csv file.
 */
void Data::read_cities() {
    int id, population;
    double demand;
    string cidade, code;
    ifstream input(CITIES);
    if (input.is_open()) {
        string line;
        getline(input, line);
        while (getline(input, line)) {
            stringstream iss(line);
            string token;
            getline(iss, cidade, ',');
            string idstr;
            getline(iss, idstr, ',');
            id = stoi(idstr);
            getline(iss, code, ',');
            string demandstr;
            getline(iss, demandstr, ',');
            demand = stod(demandstr);
            string populationstr;
            getline(iss, populationstr, ',');
            population = stoi(populationstr);
            City *city = new City(id, cidade, code, demand, population);
            cities_[code] = city;
        }
    } else {
        cout << "Could not open the file\n";
    }
}
/**
 * @brief Function used for read the pipes from the csv file and populate the relevant data structures.
 * @details Time complexity - O(n), where n is the number of entries of the Pipes.csv file.
 */
void Data::read_pipes() {
    double capacity;
    int direction;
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
            capacity = stod(capacitystr);
            string directionstr;
            getline(iss, directionstr, ',');
            direction = stoi(directionstr);
            Pipe *pipe = new Pipe(servicep_a, servicep_b, capacity, direction);
            pipes_.insert({servicep_a, pipe});
            pipes_G->addVertex(servicep_a);
            pipes_G->addVertex(servicep_b);
            if(pipe->getDirection()==0){
                pipes_G->addBidirectionalEdge(servicep_a, servicep_b, capacity);

            } else {
                pipes_G->addEdge(servicep_a, servicep_b, capacity);
            }

        }
    } else {
        cout << "Could not open the file\n";
    }

}
/**
 * @brief Function used for read the reservoirs from the csv file and populate the relevant data structures.
 * @details Time complexity - O(n), where n is the number of entries of the Reservoirs.csv file.
 */
void Data::read_reservoirs() {
    int id;
    double maxDelivery;
    string reservoirs, municipality, code;
    ifstream input(RESERVOIRS);
    if (input.is_open()) {
        string line;
        getline(input, line);
        while (getline(input, line)) {
            stringstream iss(line);
            string token;
            getline(iss, reservoirs, ',');
            getline(iss, municipality, ',');
            string idstr;
            getline(iss, idstr, ',');
            id = stoi(idstr);
            getline(iss, code, ',');
            string maxDeliverystr;
            getline(iss, maxDeliverystr, ',');
            maxDelivery = stod(maxDeliverystr);
            Reservoir *reservoir = new Reservoir(id, reservoirs, municipality, code, maxDelivery);
            reservoirs_[code] = reservoir;
        }
    } else {
        cout << "Could not open the file\n";
    }
}
/**
 * @brief Function used for read the stations from the csv file and populate the relevant data structures.
 * @details Time complexity - O(n), where n is the number of entries of the Stations.csv file.
 */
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
            code = trim(code);
            Stations *station = new Stations(id, code);
            stations_[code] = station;
        }
    } else {
        cout << "Could not open the file\n";
    }
}


/**
 * @brief Getter for the map of cities.
 * @details Time complexity - O(1)
 * @return The cities.
 */
unordered_map<string, City *> Data::getCities() {
    return cities_;
}
/**
 * @brief Getter for the map of reservoirs.
 * @details Time complexity - O(1)
 * @return The reservoirs.
 */
unordered_map<string, Reservoir *> Data::getReservoirs() {
    return reservoirs_;
}
/**
 * @brief Getter for the map of stations.
 * @details Time complexity - O(1)
 * @return The stations.
 */
unordered_map<string, Stations *> Data::getStations() {
    return stations_;
}
/**
 * @brief Getter for the map of pipes.
 * @details Time complexity - O(1)
 * @return The pipes.
 */
unordered_multimap<string, Pipe*> Data::getPipes() {
    return pipes_;
}
/**
 * @brief Getter for the graph of pipes.
 * @details Time complexity - O(1)
 * @return The graph of pipes.
 */
Graph<string> *Data::getGraph() {
    return pipes_G;
}

/**
 * @brief Function to test the given vertex 'w' and visit it if conditions are met
 * @details Time complexity - O(1)
 * @param q The queue of vertices.
 * @param e The edge.
 * @param w The vertex.
 * @param residual The residual.
 */
void Data::testAndVisit(queue< Vertex<string>*> &q, Edge<string> *e, Vertex<string> *w, double residual) {
    if (! w->isVisited() && residual > 0) {
        w->setVisited(true);
        w->setPath(e);
        q.push(w);
    }
}

/**
 * @brief Function to find an augmenting path in the graph using BFS
 * @details Time complexity - O(V + E), where V is the number of vertices and E is the number of edges
 * @param g The graph.
 * @param s The source vertex.
 * @param t The target vertex.
 * @return True if an augmenting path is found, false otherwise.
 */
bool Data::findAugmentingPath(Graph<string> *g, Vertex<string> *s, Vertex<string> *t) {
    for(auto v : g->getVertexSet()) {
        v->setVisited(false);
    }
    s->setVisited(true);
    queue<Vertex<string> *> q;
    q.push(s);
    while( ! q.empty() && ! t->isVisited()) {
        auto v = q.front();
        q.pop();
        for(auto e: v->getAdj()) {
            testAndVisit(q, e, e->getDest(), e->getWeight() - e->getFlow());
        }
        for(auto e: v->getIncoming()) {
            testAndVisit(q, e, e->getOrig(), e->getFlow());
        }
    }
    return t->isVisited();
}

/**
 * @brief Function to find the minimum residual along the path found by the BFS
 * @details Time complexity - O(V), where V is the number of vertices in the path
 * @param s The source vertex.
 * @param t The target vertex.
 * @return The minimum residual.
 */
double Data::findMinResidualAlongPath(Vertex<string> *s, Vertex<string> *t) {
    double f = INF;
    for (auto v = t; v != s; ) {
        auto e = v->getPath();
        if (e->getDest() == v) {
            f = std::min(f, e->getWeight() - e->getFlow());
            v = e->getOrig();
        }
        else {
            f = std::min(f, e->getFlow());
            v = e->getDest();
        }
    }
    return f;
}
/**
 * @brief Function to augment the flow along the path found with the given flow
 * @details Time complexity - O(V), where V is the number of vertices in the path
 * @param s The source vertex.
 * @param t The target vertex.
 * @param f The flow to augment.
 */
void Data::augmentFlowAlongPath(Vertex<string> *s, Vertex<string> *t, double f) {
    for (auto v = t; v != s; ) {
        auto e = v->getPath();
        double flow = e->getFlow();
        if (e->getDest() == v) {
            e->setFlow(flow + f);
            v = e->getOrig();
        }
        else {
            e->setFlow(flow - f);
            v = e->getDest();
        }
    }
}
/**
 * @brief Function to find the maximum flow in the graph using the Edmonds-Karp algorithm
 * @details Time complexity - O(V * E^2), where V is the number of vertices and E is the number of edges
 * @param g The graph.
 * @param source The source vertex.
 * @param target The target vertex.
 */
void Data::edmondsKarpMaxFlow(Graph<string> *g, string source, string target) {
    Vertex<string> *s = g->findVertex(source);
    Vertex<string> *t = g->findVertex(target);
    if (s == nullptr || t == nullptr || s == t)
        throw std::logic_error("Invalid source and/or target vertex");
    for (auto v: g->getVertexSet()) {
        for (auto e: v->getAdj()) {
            e->setFlow(0);
        }
    }
    while (findAugmentingPath(g, s, t)) {
        double f = findMinResidualAlongPath(s, t);
        augmentFlowAlongPath(s, t, f);
    }
}
/**
 * @brief Function to create the super source and super sink vertices and add the corresponding edges to the graph
 * @details Time complexity - O(1)
 * @param g The graph.
 */
void Data::createSuperSourceandSink(Graph<string> *g) {
    g->addVertex("superSource");
    g->addVertex("superSink");

    for(const auto& city : cities_){
        g->addEdge(city.first, "superSink" , city.second->getDemand());
    }
    for(const auto& reservoir : reservoirs_){
        g->addEdge("superSource", reservoir.first, reservoir.second->getMaxDelivery());
    }
}
/**
 * @brief Function to destroy the super source and super sink vertices
 * @details Time complexity - O(1)
 * @param g The graph.
 */
void Data::destroySuperSourceandSink(Graph<string> *g) {
    g->removeVertex("superSource");
    g->removeVertex("superSink");
}
/**
 * @brief Function to run the Edmonds-Karp algorithm and calculate the maximum flow in the graph
 * @details Time complexity - O(V * E^2), where V is the number of vertices and E is the number of edges
 */
void Data::run(){
    createSuperSourceandSink(pipes_G);
    edmondsKarpMaxFlow(pipes_G, "superSource", "superSink");
    destroySuperSourceandSink(pipes_G);
}
/**
 * @brief Function to get the maximum flow for each city in the graph
 * @details Time complexity - O(V * E^2), where V is the number of vertices and E is the number of edges
 * @return A map with the maximum flow for each city.
 */
map<string, double> Data::getMaxFlowForEachCity() {
    run();
    map<string, double> cityMaxFlows;

    for (const auto& cityPair : cities_) {
        string cityCode = cityPair.first;
        Vertex<string>* cityVertex = pipes_G->findVertex(cityCode);
        double maxFlow = 0.0;

        for (auto edge : cityVertex->getIncoming()) {
            maxFlow += edge->getFlow();
        }

        cityMaxFlows[cityCode] = maxFlow;
    }

    return cityMaxFlows;
}
/**
 * @brief Function to print the maximum flow for each city in the graph
 * @details Time complexity - O(V * E^2), where V is the number of vertices and E is the number of edges
 */
void Data::printMaxFlowForEachCity() {
    std::map<string, double> cityMaxFlows = getMaxFlowForEachCity();

    double totalMaxFlow = 0.0;
    vector<pair<string, double>> cityMaxFlowsVec(cityMaxFlows.begin(), cityMaxFlows.end());

    sort(cityMaxFlowsVec.begin(), cityMaxFlowsVec.end(), [](const pair<string, double>& a, const pair<string, double>& b) {
        int numA = stoi(a.first.substr(2));
        int numB = stoi(b.first.substr(2));
        return numA < numB;
    });

    for (const auto& cityFlowPair : cityMaxFlowsVec) {
        cout << "City: " << cityFlowPair.first << ", Max Flow: " << cityFlowPair.second << std::endl;
        totalMaxFlow += cityFlowPair.second;
    }

    std::cout << "Total Max Flow: " << totalMaxFlow << std::endl;
}
/**
 * @brief Function to check the water supply for each city in the graph
 * @details Time complexity - O(V * E^2), where V is the number of vertices and E is the number of edges
 * @return A map with the deficit for each city.
 */
map<string, double> Data::checkWaterSupply() {
    map<string, double> deficitCities;
    map<string, double> cityMaxFlows = getMaxFlowForEachCity();

    for (const auto& cityPair : cities_) {
        string cityCode = cityPair.first;
        double cityDemand = cityPair.second->getDemand();

        double maxFlow = cityMaxFlows[cityCode];
        if (maxFlow < cityDemand) {
            deficitCities[cityCode] = cityDemand - maxFlow;
        }
    }

    return deficitCities;
}
/**
 * @brief Function to get the statistics of the graph
 * @details Time complexity - O(V * E^2), where V is the number of vertices and E is the number of edges
 */
void Data::getStats() {
    run();
    double totalDifference = 0;
    double maxDifference = 0;
    int count = 0;

    for (auto v: pipes_G->getVertexSet()) {
        for (auto e: v->getAdj()) {
            double difference = e->getWeight() - e->getFlow();
            totalDifference += difference;
            maxDifference = max(maxDifference, difference);
            count++;
        }
    }

    double averageDifference = totalDifference / count;
    double variance = 0;

    for (auto v: pipes_G->getVertexSet()) {
        for (auto e: v->getAdj()) {
            double difference = e->getWeight() - e->getFlow();
            variance += pow(difference - averageDifference, 2);
        }
    }

    variance = variance / count;
    variance = sqrt(variance);

    cout << "Average difference: " << averageDifference << endl;
    cout << "Variance: " << variance << endl;
    cout << "Max difference: " << maxDifference << endl;
}

void Data::balanceLoad() {
    run();
    double totalDifference = 0;
    double maxDifference = 0;
    int count = 0;

    for (auto v : pipes_G->getVertexSet()) {
        for (auto e : v->getAdj()) {
            double difference = e->getWeight() - e->getFlow();
            totalDifference += difference;
            maxDifference = max(maxDifference, difference);
            count++;
        }
    }

    double averageDifference = totalDifference / count;
    double variance = 0;

    for (auto v : pipes_G->getVertexSet()) {
        for (auto e : v->getAdj()) {
            double difference = e->getWeight() - e->getFlow();
            variance += pow(difference - averageDifference, 2);
        }
    }

    variance = variance / count;
    variance = sqrt(variance);

    cout << "Initial metrics:" << endl;
    cout << "Average difference: " << averageDifference << endl;
    cout << "Variance: " << variance << endl;
    cout << "Max difference: " << maxDifference << endl;

    // Balance the load
    for (auto v : pipes_G->getVertexSet()) {
        for (auto e : v->getAdj()) {
            double difference = e->getWeight() - e->getFlow();

            if (difference > averageDifference) {
                // Try to redistribute the flow to other edges
                for (auto v2 : pipes_G->getVertexSet()) {
                    for (auto e2 : v2->getAdj()) {
                        double otherDifference = e2->getWeight() - e2->getFlow();

                        if (otherDifference < averageDifference) {
                            double transfer = min(difference - averageDifference, averageDifference - otherDifference);
                            e->setFlow(e->getFlow() + transfer);
                            e2->setFlow(e2->getFlow() - transfer);
                        }
                    }
                }
            }
        }
    }

    totalDifference = 0;
    maxDifference = 0;
    count = 0;

    for (auto v : pipes_G->getVertexSet()) {
        for (auto e : v->getAdj()) {
            double difference = e->getWeight() - e->getFlow();
            totalDifference += difference;
            maxDifference = max(maxDifference, difference);
            count++;
        }
    }

    averageDifference = totalDifference / count;
    variance = 0;

    for (auto v : pipes_G->getVertexSet()) {
        for (auto e : v->getAdj()) {
            double difference = e->getWeight() - e->getFlow();
            variance += pow(difference - averageDifference, 2);
        }
    }

    variance = variance / count;
    variance = sqrt(variance);

    cout << "Final metrics:" << endl;
    cout << "Average difference: " << averageDifference << endl;
    cout << "Variance: " << variance << endl;
    cout << "Max difference: " << maxDifference << endl;
    reset();
}
/**
 * @brief Function to remove a reservoir from the graph and check the water supply for each city
 * @details Time complexity - O(V * E^2), where V is the number of vertices and E is the number of edges
 * @param reservoirCode The code of the reservoir to remove.
 * @return A map with the affected cities and the additional deficit.
 */
map<string, pair<double, double>> Data::removeReservoirAndCheckSupply(string reservoirCode) {
    map<string, double> initialDeficitCities = checkWaterSupply();

    pipes_G->removeVertex(reservoirCode);
    reservoirs_.erase(reservoirCode);

    map<string, double> deficitCities = checkWaterSupply();

    map<string, pair<double, double>> affectedCities;

    for (const auto& cityPair : deficitCities) {
        double initialDeficit = initialDeficitCities.find(cityPair.first) != initialDeficitCities.end() ? initialDeficitCities[cityPair.first] : 0;
        double additionalDeficit = cityPair.second - initialDeficit;
        if(additionalDeficit == 0){
            continue;
        }
        affectedCities[cityPair.first] = make_pair(additionalDeficit, cityPair.second);
    }

    reset();
    return affectedCities;
}
/**
 * @brief Function to remove a station from the graph and check the water supply for each city
 * @details Time complexity - O(V * E^2), where V is the number of vertices and E is the number of edges
 * @param stationCode The code of the station to remove.
 * @return A map with the affected cities and the additional deficit.
 */
map<string, pair<double, double>> Data::removeStationAndCheckSupply(string stationCode) {
    map<string, double> initialDeficitCities = checkWaterSupply();

    pipes_G->removeVertex(stationCode);
    stations_.erase(stationCode);

    map<string, double> deficitCities = checkWaterSupply();

    map<string, pair<double, double>> affectedCities;

    for (const auto& cityPair : deficitCities) {
        double initialDeficit = initialDeficitCities.find(cityPair.first) != initialDeficitCities.end() ? initialDeficitCities[cityPair.first] : 0;
        double additionalDeficit = cityPair.second - initialDeficit;
        if(additionalDeficit == 0){
            continue;
        }
        affectedCities[cityPair.first] = make_pair(additionalDeficit, cityPair.second);
    }

    reset();
    return affectedCities;
}

/**
 * @brief Function to rupture a pipeline from the graph and check the water supply for each city
 * @details Time complexity - O(V * E^2), where V is the number of vertices and E is the number of edges
 * @param pipesToRupture The pipes to rupture.
 * @return A map with the affected cities and the additional deficit.
 */
map<string, pair<double, double>> Data::rupturePipelineAndCheckSupply(vector<pair<string, string>> pipesToRupture) {
    map<string, double> initialdeficitCities = checkWaterSupply();


    for (const auto& pipe : pipesToRupture) {
        string servicePointA = pipe.first;
        string servicePointB = pipe.second;

        bool pipeExists = false;
        for (auto& pipePair : pipes_) {
            if (pipePair.first == servicePointA && pipePair.second->getServicePointB() == servicePointB) {
                pipeExists = true;
                break;
            }
        }

        if (!pipeExists) {
            cout << "Pipe from " << servicePointA << " to " << servicePointB << " does not exist. Skipping..." << endl;
            continue;
        }
        for(auto e: pipes_G->getVertexSet()){
            for(auto edge: e->getAdj()){
                if(edge->getDest()->getInfo() == servicePointB && edge->getOrig()->getInfo() == servicePointA){
                    edge->setFlow(0);
                    edge->setWeight(0);
                }
                if(edge->getDest()->getInfo() == servicePointA && edge->getOrig()->getInfo() == servicePointB){
                    edge->setFlow(0);
                    edge->setWeight(0);
                }
            }
        }
        for (auto& pipePair : pipes_) {
            if (pipePair.first == servicePointA && pipePair.second->getServicePointB() == servicePointB) {
                pipePair.second->setCapacity(0);
                break;
            }
        }
    }

    map<string, double> deficitCities = checkWaterSupply();

    map<string, pair<double, double>> affectedCities;

    for (const auto& cityPair : deficitCities) {
        double initialDeficit = initialdeficitCities.find(cityPair.first) != initialdeficitCities.end() ? initialdeficitCities[cityPair.first] : 0;
        double additionalDeficit = cityPair.second - initialDeficit;
        if(additionalDeficit == 0){
            continue;
        }
        affectedCities[cityPair.first] = make_pair(additionalDeficit, cityPair.second);
    }
    reset();
    return affectedCities;
}
/**
 * @brief Function to reset the graph and the data structures to their initial state after a removal or rupture
 * @details Time complexity - O(n), where n is the number of entries of the csv files.
 */
void Data::reset() {
    delete pipes_G;
    pipes_.clear();
    cities_.clear();
    reservoirs_.clear();
    stations_.clear();
    pipes_G = new Graph<string>();
    read_stations();
    read_reservoirs();
    read_cities();
    read_pipes();
}