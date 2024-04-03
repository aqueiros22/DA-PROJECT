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
            pipes_G->addVertex(code);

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
            Pipe *pipe = new Pipe(servicep_a, servicep_b, capacity, direction);
            pipes_.insert({servicep_a, pipe});
            if(pipe->getDirection()==1){
                pipes_G->addEdge(servicep_a, servicep_b, capacity);
            } else {
                pipes_G->addBidirectionalEdge(servicep_a, servicep_b, capacity);
            }

        }
    } else {
        cout << "Could not open the file\n";
    }

}

void Data::read_reservoirs() {
    int id, maxDelivery;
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
            maxDelivery = stoi(maxDeliverystr);
            Reservoir *reservoir = new Reservoir(id, reservoirs, municipality, code, maxDelivery);
            reservoirs_[code] = reservoir;

            pipes_G->addVertex(code);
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
            pipes_G->addVertex(code);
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
        cout << "Reservoir: " << reservoir.first << " Max Delivery: " << reservoir.second->getMaxDelivery() << endl;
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
    printReservoirEdgesAndFlows();
    printSuperSourceEdgesAndFlows();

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

    for (const auto& cityFlowPair : cityMaxFlows) {
        std::cout << "City: " << cityFlowPair.first << ", Max Flow: " << cityFlowPair.second << std::endl;
        totalMaxFlow += cityFlowPair.second;
    }

    std::cout << "Total Max Flow: " << totalMaxFlow << std::endl;
}
void Data::printReservoirEdgesAndFlows() {
    for (const auto& reservoirPair : reservoirs_) {
        string reservoirCode = reservoirPair.first;
        Vertex<string>* reservoirVertex = pipes_G->findVertex(reservoirCode);
        double maxFlow = reservoirPair.second->getMaxDelivery();

        std::cout << "Reservoir: " << reservoirCode << ", Max Delivery: " << maxFlow << std::endl;

        for (auto edge : reservoirVertex->getAdj()) {
            std::cout << "Edge to: " << edge->getDest()->getInfo() << ", Flow: " << edge->getFlow() << std::endl;
        }
    }
}
void Data::printSuperSourceEdgesAndFlows() {
    Vertex<string>* superSourceVertex = pipes_G->findVertex("superSource");
    if (superSourceVertex == nullptr) {
        throw std::logic_error("Super source vertex not found");
    }

    std::cout << "Super Source Edges and Flows:\n";
    for (auto edge : superSourceVertex->getAdj()) {
        std::cout << "Edge to: " << edge->getDest()->getInfo()
                  << ", Flow: " << edge->getFlow() << std::endl;
    }
}