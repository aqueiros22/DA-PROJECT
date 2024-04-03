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
                pipes_G->addEdge(servicep_a, servicep_b, capacity);
                pipes_G->addEdge(servicep_b, servicep_a, capacity);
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


void Data::testAndVisit(std::queue< Vertex<string>*> &q, Edge<string> *e, Vertex<string> *w, double residual) {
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
    std::queue<Vertex<string> *> q;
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
double Data::edmondsKarpMaxFlow(Graph<string> *g, string target) {
    Vertex<string>* t = g->findVertex(target);
    if (t == nullptr)
        throw std::logic_error("Invalid target vertex");

    // Initialize the flow to 0 for all edges
    for (auto v : g->getVertexSet()) {
        for (auto e: v->getAdj()) {
            e->setFlow(0);
        }
    }

    for (auto s : reservoirs_) {
        Vertex<string>* source = g->findVertex(s.first);
        if (source != nullptr && source != t) {
            for (auto v : g->getVertexSet()) {
                v->setVisited(false);
            }
            double maxDelivery = reservoirs_[s.first]->getMaxDelivery();
            double totalFlow = 0;

            while (findAugmentingPath(g, source, t)) {

                double remainingCapacity = maxDelivery - totalFlow;
                double f = min(findMinResidualAlongPath(source, t), remainingCapacity);
                augmentFlowAlongPath(source, t, f);

                totalFlow += f;
                if (totalFlow >= maxDelivery) {
                    break;
                }
            }
        }
    }
    double maxFlow = 0;
    for (auto e : t->getIncoming()) {
        maxFlow += e->getFlow();
    }
    if(maxFlow > cities_[target]->getDemand()){
        maxFlow = cities_[target]->getDemand();
    }

    return maxFlow;
}

void Data::maxFlowToAllCities(Graph<string> *g) {
    double totalMaxFlow = 0;

    vector<pair<string, City*>> cities(cities_.begin(), cities_.end());

    sort(cities.begin(), cities.end(), [](const pair<string, City*>& a, const pair<string, City*>& b) {
        int numA = stoi(a.first.substr(2));
        int numB = stoi(b.first.substr(2));
        return numA < numB;
    });

    for (const auto& pair : cities) {
        string cityCode = pair.first;
        double cityMaxFlow = edmondsKarpMaxFlow(g, cityCode);
        totalMaxFlow += cityMaxFlow;

        cout << "City: " << pair.first << ", Max Flow: " << cityMaxFlow << endl;
    }

    cout << "Total Max Flow: " << totalMaxFlow << endl;
}



std::map<string, double> Data::checkWaterSupply() {
    std::map<string, double> deficitCities;

    for (const auto& cityPair : cities_) {
        string cityCode = cityPair.first;
        double cityDemand = cityPair.second->getDemand();


        double maxFlow = 0;
        for (const auto& reservoirPair : reservoirs_) {
            string reservoirCode = reservoirPair.first;
            maxFlow = edmondsKarpMaxFlow(pipes_G, cityCode);
            if (maxFlow < cityDemand) {
                deficitCities[cityCode] = cityDemand - maxFlow;
            }
        }
    }

    return deficitCities;
}

void Data::balanceLoad() {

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
}
std::map<string, double> Data::removeReservoirAndCheckSupply(string reservoirCode) {
    std::map<string, double> initialDeficitCities = checkWaterSupply();

    pipes_G->removeVertex(reservoirCode);
    reservoirs_.erase(reservoirCode);

    std::map<string, double> deficitCities = checkWaterSupply();

    std::map<string, double> affectedCities;

    for (const auto& cityPair : deficitCities) {
        if (initialDeficitCities.find(cityPair.first) == initialDeficitCities.end() || cityPair.second > initialDeficitCities[cityPair.first]) {
            affectedCities[cityPair.first] = cityPair.second;
        }
    }

    reset();
    return affectedCities;
}

std::map<string, double> Data::removeStationAndCheckSupply(string stationCode) {

    std::map<string, double> initialDeficitCities = checkWaterSupply();

    pipes_G->removeVertex(stationCode);
    stations_.erase(stationCode);

    std::map<string, double> deficitCities = checkWaterSupply();

    std::map<string, double> affectedCities;

    for (const auto& cityPair : deficitCities) {

        if (initialDeficitCities.find(cityPair.first) == initialDeficitCities.end() || cityPair.second > initialDeficitCities[cityPair.first]) {
            affectedCities[cityPair.first] = cityPair.second;
        }
    }
    reset();
    return affectedCities;
}


std::map<string, double> Data::rupturePipelineAndCheckSupply(std::vector<std::pair<string, string>> pipesToRupture) {
    std::map<string, double> initialdeficitCities = checkWaterSupply();
    // Save the current state of the graph and the pipes
    Graph<string>* originalGraph = pipes_G;
    unordered_multimap<string, Pipe*> originalPipes = pipes_;

    for (const auto& pipe : pipesToRupture) {
        string servicePointA = pipe.first;
        string servicePointB = pipe.second;

        for(auto e: pipes_G->getVertexSet()){
            for(auto edge: e->getAdj()){
                if(edge->getDest()->getInfo() == servicePointB && edge->getOrig()->getInfo() == servicePointA){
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

    // Check the water supply to all cities
    std::map<string, double> deficitCities = checkWaterSupply();

    // Restore the graph and the pipes to their original state
    pipes_G = originalGraph;
    pipes_ = originalPipes;
    std::map<string, double> affectedCities;

    for (const auto& cityPair : deficitCities) {
        if (initialdeficitCities.find(cityPair.first) == initialdeficitCities.end() || cityPair.second > initialdeficitCities[cityPair.first]) {
            affectedCities[cityPair.first] = cityPair.second;
        }
    }
    reset();
    return affectedCities;
}
void Data::reset() {

    delete pipes_G;
    for (auto& pipePair : pipes_) {
        delete pipePair.second;
    }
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