//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Data.h"

Data::Data(){
    pipes_G = new Graph<string>();
    read_stations();
    read_reservoirs();
    read_cities();
    read_pipes();
}
#include <cctype>
#include <locale>
#include <map>
#include <valarray>
#include <set>

inline std::string ltrim(std::string s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));
    return s;
}

inline std::string rtrim(std::string s) {
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base(), s.end());
    return s;
}

inline std::string trim(std::string s) {
    return ltrim(rtrim(s));
}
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



unordered_map<string, City *> Data::getCities() {
    return cities_;
}

unordered_map<string, Reservoir *> Data::getReservoirs() {
    return reservoirs_;
}

unordered_map<string, Stations *> Data::getStations() {
    return stations_;
}

unordered_multimap<string, Pipe*> Data::getPipes() {
    return pipes_;
}

Graph<string> *Data::getGraph() {
    return pipes_G;
}


void Data::testAndVisit(queue< Vertex<string>*> &q, Edge<string> *e, Vertex<string> *w, double residual) {
    if (! w->isVisited() && residual > 0) {
        w->setVisited(true);
        w->setPath(e);
        q.push(w);
    }
}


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
void Data::destroySuperSourceandSink(Graph<string> *g) {
    g->removeVertex("superSource");
    g->removeVertex("superSink");
}
void Data::run(){
    createSuperSourceandSink(pipes_G);
    edmondsKarpMaxFlow(pipes_G, "superSource", "superSink");
    destroySuperSourceandSink(pipes_G);
}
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
                    pipes_G->removeEdge(servicePointA, servicePointB);
                    pipes_G->removeEdge(servicePointB, servicePointA);
                    break;
                }
            }
        }

        for (auto it = pipes_.begin(); it != pipes_.end(); ) {
            if (it->first == servicePointA && it->second->getServicePointB() == servicePointB) {
                it = pipes_.erase(it);
            } else {
                ++it;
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