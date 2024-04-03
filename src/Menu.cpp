//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Menu.h"


void maxflow(Data& data) {
    string target;
    char choice;

    cout << "Do you want to calculate the maximum flow for a single city or for all cities? (s/a): ";
    cin >> choice;

    if (choice == 's' || choice == 'S') {
        cout << "Enter the target city code: ";
        cin >> target;
        if (data.getGraph()->findVertex(target) == nullptr) {
            cout << "Invalid city code. Please try again." << endl;
            return;
        }
        cout << "Maximum flow to " << target  << ": " <<
             data.edmondsKarpMaxFlow(data.getGraph(), target) << endl;
    } else if (choice == 'a' || choice == 'A') {
        data.maxFlowToAllCities(data.getGraph());
    } else {
        cout << "Invalid choice. Please try again." << endl;
    }
}
void watersuply(Data& data) {
    std::map<string, double> deficitCities = data.checkWaterSupply();

    if (deficitCities.empty()) {
        cout << "All cities can be supplied with the desired water rate level." << endl;
    } else {
        cout << "The following cities cannot be supplied with the desired water rate level:" << endl;
        for (const auto& pair : deficitCities) {
            cout << "City: " << pair.first << ", Deficit: " << pair.second << endl;
        }
    }
}
void removeReservoir(Data& data) {
    string reservoirCode;
    cout << "Enter the code of the reservoir to remove: ";
    cin >> reservoirCode;
    if (data.getReservoirs().find(reservoirCode) == data.getReservoirs().end()) {
        cout << "Invalid station code. Please try again." << endl;
        return;
    }
    std::map<string, double> affectedCities = data.removeReservoirAndCheckSupply(reservoirCode);
    if (!affectedCities.empty()) {
        cout << "When station " << reservoirCode << " is removed, the following cities are affected:" << endl;
        for (const auto& cityPair : affectedCities) {
            cout << "City: " << cityPair.first << ", Deficit: " << cityPair.second << endl;
        }
    } else {
        cout << "When station " << reservoirCode << " is removed, no cities are affected." << endl;
    }
}

void removeStation(Data& data) {
    string stationCode;
    cout << "Enter the code of the station to remove: ";
    cin >> stationCode;
    if (data.getStations().find(stationCode) == data.getStations().end()) {
        cout << "Invalid station code. Please try again." << endl;
        return;
    }
    std::map<string, double> affectedCities = data.removeStationAndCheckSupply(stationCode);
    if (!affectedCities.empty()) {
        cout << "When station " << stationCode << " is removed, the following cities are affected:" << endl;
        for (const auto& cityPair : affectedCities) {
            cout << "City: " << cityPair.first << ", Deficit: " << cityPair.second << endl;
        }
    } else {
        cout << "When station " << stationCode << " is removed, no cities are affected." << endl;
    }
}

void rupturePipeline(Data& data) {
    string servicePointA, servicePointB;
    cout << "Enter the code of the source service point: ";
    cin >> servicePointA;
    cout << "Enter the code of the sink service point: ";
    cin >> servicePointB;
    bool pipeExists = false;
    for (auto i : data.getPipes()){
        if (i.second->getServicePointB() == servicePointB || i.second->getServicePointA() == servicePointA){
            pipeExists = true;
            break;
        }
    }
    if (!pipeExists){
        cout << "Invalid service point identifier. Please try again." << endl;
        return;
    }

    std::map<string, double> affectedCities = data.rupturePipelineAndCheckSupply(servicePointA, servicePointB);
    if (!affectedCities.empty()) {
        cout << "When the pipeline between " << servicePointA << " and " << servicePointB << " is ruptured, the following cities are affected:" << endl;
        for (const auto& cityPair : affectedCities) {
            cout << "City: " << cityPair.first << ", Deficit: " << cityPair.second << endl;
        }
    } else {
        cout << "When the pipeline between " << servicePointA << " and " << servicePointB << " is ruptured, no cities are affected." << endl;
    }
}

Menu::Menu() {
    this->addItem("Maxflow", [this]() { maxflow(this->data); });
    this->addItem("Check water supply", [this]() { watersuply(this->data); });
    this->addItem("Balance load", [this]() { this->data.balanceLoad(); });
    this->addItem("Remove reservoir and check supply", [this]() { removeReservoir(this->data); });
    this->addItem("Remove station and check supply", [this]() { removeStation(this->data); });
    this->addItem("Rupture pipeline and check supply", [this]() { rupturePipeline(this->data); });
}

void Menu::addItem(const std::string& label, const std::function<void()>& action) {
    this->menuItems.push_back(std::make_pair(label, action));

}

void Menu::display() const {
    std::cout << "Menu:\n";
    for (size_t i = 0; i < this->menuItems.size(); ++i) {
        std::cout << i + 1 << ". " << this->menuItems[i].first << '\n';
    }
    std::cout << "0. Exit\n";
}

void Menu::executeChoice(int choice) const {
    if (choice >= 0 && static_cast<size_t>(choice) <= this->menuItems.size()) {
        if (choice == 0) {
            std::cout << "Exiting...\n";
        } else {
            std::cout << "Executing: " << this->menuItems[choice - 1].first << '\n';
            this->menuItems[choice - 1].second(); // Call the corresponding action
        }
    } else {
        std::cout << "Invalid choice. Please try again.\n";
    }
}

void Menu::run() const {
    int choice;
    do {
        this->display();
        std::cout << "Enter your choice (0 to exit): ";
        std::cin >> choice;
        this->executeChoice(choice);
    } while (choice != 0);
}