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
    addSuperSource();
}
#include <cctype>
#include <locale>
#include <map>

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

void Data::printCities(const unordered_map<string, City*>& cities) {
    cout << "Cities:" << endl;
    for (const auto& pair : cities) {
        cout << "City code: " << pair.first << endl;
    }
}

void Data::printReservoirs(const unordered_map<string, Reservoir*>& reservoirs) {
    cout << "Reservoirs:" << endl;
    for (const auto& pair : reservoirs) {
        cout << "Reservoir code: " << pair.first << endl;
    }
}

void Data::printStations(const unordered_map<string, Stations*>& stations) {
    cout << "Stations:" << endl;
    for (const auto& pair : stations) {
        cout << "Station code: " << pair.first << endl;
    }
}
void Data::printPipes(const unordered_multimap<string, Pipe*>& pipes) {
    cout << "Pipes:" << endl;
    for (const auto& pair : pipes) {
        cout << "Service Point A: " << pair.first << " Service Point B: " << pair.second->getServicePointB() << endl;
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

    // Set the supersource as the source
    Vertex<string>* source = g->findVertex("supersource");
    if (source == nullptr)
        throw std::logic_error("Supersource not found");

    // Reset the visited flag for each vertex
    for (auto v : g->getVertexSet()) {
        v->setVisited(false);
    }

    // Run the Edmonds-Karp algorithm for the supersource
    while (findAugmentingPath(g, source, t)) {
        double f = findMinResidualAlongPath(source, t);
        augmentFlowAlongPath(source, t, f);
    }

    double maxFlow = 0;
    for (auto e : t->getIncoming()) {
        maxFlow += e->getFlow();
    }

    // Ensure the max flow does not exceed the demand of the city
    if (cities_.find(t->getInfo()) != cities_.end()) {
        maxFlow = min(maxFlow, cities_[t->getInfo()]->getDemand());
    }

    return maxFlow;
}

void Data::maxFlowToAllCities(Graph<string> *g) {
    double totalMaxFlow = 0;

    // Insert cities into a vector
    vector<pair<string, City*>> cities(cities_.begin(), cities_.end());

    // Sort cities by code
    sort(cities.begin(), cities.end(), [](const pair<string, City*>& a, const pair<string, City*>& b) {
        // Extract the number from the city code and use it for comparison
        int numA = stoi(a.first.substr(2));
        int numB = stoi(b.first.substr(2));
        return numA < numB;
    });

    for (const auto& pair : cities) {
        string cityCode = pair.first;
        double cityMaxFlow = edmondsKarpMaxFlow(g, cityCode);
        totalMaxFlow += cityMaxFlow;

        // Print the city and its max flow
        cout << "City: " << pair.first << ", Max Flow: " << cityMaxFlow << endl;
    }

    // Print the total max flow
    cout << "Total Max Flow: " << totalMaxFlow << endl;
}

void Data::addSuperSource() {
    // Add the supersource vertex to the graph
    pipes_G->addVertex("supersource");

    // For each reservoir, add an edge from the supersource
    for (const auto& pair : reservoirs_) {
        string reservoirCode = pair.first;
        int maxDelivery = pair.second->getMaxDelivery();
        pipes_G->addEdge("supersource", reservoirCode, maxDelivery);
    }
}

std::map<string, double> Data::checkWaterSupply() {
    std::map<string, double> deficitCities;

    // Iterate over each city
    for (const auto& cityPair : cities_) {
        string cityCode = cityPair.first;
        double cityDemand = cityPair.second->getDemand();

        // Calculate the maximum flow from all reservoirs to the city
        double maxFlow = 0;
        for (const auto& reservoirPair : reservoirs_) {
            string reservoirCode = reservoirPair.first;
            maxFlow = edmondsKarpMaxFlow(pipes_G, cityCode);


            // If the maximum flow is less than the demand of the city, add the city to the deficit map
            if (maxFlow < cityDemand) {
                deficitCities[cityCode] = cityDemand - maxFlow;
            }
        }
    }

    return deficitCities;
}