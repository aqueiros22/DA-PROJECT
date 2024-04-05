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
        map<string, double> cityMaxFlows = data.getMaxFlowForEachCity();
        cout << "Maximum flow to " << target  << ": " << cityMaxFlows[target] << endl;
    } else if (choice == 'a' || choice == 'A') {
        data.printMaxFlowForEachCity();
    } else {
        cout << "Invalid choice. Please try again." << endl;
    }
}
/**
 * @brief Prints the cities that cannot be supplied with the desired water rate level.
 * @details Time complexity - O(n log n), where n is the number of cities in deficit in the data.
 * @param data The data of the menu.
 */
void watersuply(Data& data) {
    map<string, double> deficitCitiesMap = data.checkWaterSupply();


    vector<pair<string, double>> deficitCities(deficitCitiesMap.begin(), deficitCitiesMap.end());


    sort(deficitCities.begin(), deficitCities.end(), [](const pair<string, double>& a, const pair<string, double>& b) {
        int numA = std::stoi(a.first.substr(2));
        int numB = std::stoi(b.first.substr(2));
        return numA < numB;
    });

    if (deficitCities.empty()) {
        cout << "All cities can be supplied with the desired water rate level." << endl;
    } else {
        cout << "The following cities cannot be supplied with the desired water rate level:" << endl;
        for (const auto& pair : deficitCities) {
            cout << "City: " << pair.first << ", Deficit: " << pair.second << endl;
        }
    }
}
/**
 * @brief Print the cities deficit when a reservoir is removed.
 * @details Time complexity - O(n log n), where n is the number of cities affected by the removal of the reservoir.
 * @param data The data of the menu.
 */
void removeReservoir(Data& data) {
    string reservoirCode;
    cout << "Enter the code of the reservoir to remove: ";
    cin >> reservoirCode;
    if (data.getReservoirs().find(reservoirCode) == data.getReservoirs().end()) {
        cout << "Invalid station code. Please try again." << endl;
        return;
    }
    map<string, pair<double, double>> affectedCitiesMap = data.removeReservoirAndCheckSupply(reservoirCode);

    std::vector<std::pair<string, pair<double, double>>> affectedCities(affectedCitiesMap.begin(), affectedCitiesMap.end());

    std::sort(affectedCities.begin(), affectedCities.end(), [](const std::pair<string, pair<double, double>>& a, const std::pair<string, pair<double, double>>& b) {
        int numA = std::stoi(a.first.substr(2));
        int numB = std::stoi(b.first.substr(2));
        return numA < numB;
    });

    if (!affectedCities.empty()) {
        cout << "When reservoir " << reservoirCode << " is removed, the following cities are affected:" << endl;
        for (const auto& cityPair : affectedCities) {
            cout << "City: " << cityPair.first << ", Deficit caused by the reservoir: " << cityPair.second.first << ", Total Deficit: " << cityPair.second.second << endl;
        }
    } else {
        cout << "When reservoir " << reservoirCode << " is removed, no cities are affected." << endl;
    }
}
/**
 * @brief Print the cities deficit when a station is removed.
 * @details Time complexity - O(n log n), where n is the number of cities affected by the removal of the station.
 * @param data The data of the menu.
 */
void removeStation(Data& data) {
    string stationCode;
    cout << "Enter the code of the station to remove: ";
    cin >> stationCode;
    if (data.getStations().find(stationCode) == data.getStations().end()) {
        cout << "Invalid station code. Please try again." << endl;
        return;
    }
    map<string, pair<double, double>> affectedCitiesMap = data.removeStationAndCheckSupply(stationCode);


    vector<pair<string, pair<double, double>>> affectedCities(affectedCitiesMap.begin(), affectedCitiesMap.end());


    sort(affectedCities.begin(), affectedCities.end(), [](const pair<string, pair<double, double>>& a, const pair<string, pair<double, double>>& b) {
        int numA = stoi(a.first.substr(2));
        int numB = stoi(b.first.substr(2));
        return numA < numB;
    });

    if (!affectedCities.empty()) {
        cout << "When station " << stationCode << " is removed, the following cities are affected:" << endl;
        for (const auto& cityPair : affectedCities) {
            cout << "City: " << cityPair.first << ", Deficit caused by the station: " << cityPair.second.first << ", Total Deficit: " << cityPair.second.second << endl;
        }
    } else {
        cout << "When station " << stationCode << " is removed, no cities are affected." << endl;
    }
}
/**
 * @brief Print the cities deficit when a pipeline is ruptured.
 * @details Time complexity - O(n log n), where n is the number of cities affected by the rupture of the pipeline.
 * @param data The data of the menu.
 */
void rupturePipeline(Data& data) {
    int numPipes;
    cout << "Enter the number of pipelines to rupture: ";
    cin >> numPipes;

    vector<pair<string, string>> pipesToRupture;
    for (int i = 0; i < numPipes; i++) {
        string servicePointA, servicePointB;
        cout << "Enter the code of the source service point for pipe " << i+1 << ": ";
        cin >> servicePointA;
        cout << "Enter the code of the sink service point for pipe " << i+1 << ": ";
        cin >> servicePointB;
        pipesToRupture.push_back({servicePointA, servicePointB});
    }

    map<string, pair<double,double>> affectedCitiesMap = data.rupturePipelineAndCheckSupply(pipesToRupture);


    vector<pair<string, pair<double, double>>> affectedCities(affectedCitiesMap.begin(), affectedCitiesMap.end());


    sort(affectedCities.begin(), affectedCities.end(), [](const pair<string, pair<double, double>>& a, const pair<string, pair<double, double>>& b) {
        int numA = std::stoi(a.first.substr(2));
        int numB = std::stoi(b.first.substr(2));
        return numA < numB;
    });

    if (!affectedCities.empty()) {
        cout << "When the specified pipelines are ruptured, the following cities are affected:" << endl;
        for (const auto& cityPair : affectedCities) {
            cout << "City: " << cityPair.first << ", Deficit caused by the pipes: " << cityPair.second.first << ", Total Deficit: " << cityPair.second.second << endl;
        }
    } else {
        cout << "When the specified pipelines are ruptured, no cities are affected." << endl;
    }
}
/**
 * @brief Constructor for the Menu class that initializes an object with data.
 * @details Time complexity - O(1)
 * @param data The data of the menu.
 */
Menu::Menu() {
    this->addItem("Maxflow", [this]() { maxflow(this->data); });
    this->addItem("Check water supply", [this]() { watersuply(this->data); });
    this->addItem("Statistics", [this]() { data.getStats(); });
    this->addItem("Balance load", [this]() { this->data.balanceLoad(); });
    this->addItem("Remove reservoir and check supply", [this]() { removeReservoir(this->data); });
    this->addItem("Remove station and check supply", [this]() { removeStation(this->data); });
    this->addItem("Rupture pipeline and check supply", [this]() { rupturePipeline(this->data); });
}
/**
 * @brief Adds an item to the menu.
 * @details Time complexity - O(1)
 * @param label The name of the item.
 * @param action The action of the item.
 */
void Menu::addItem(const string& label, const function<void()>& action) {
    this->menuItems.push_back(std::make_pair(label, action));

}
/**
 * @brief Displays the menu.
 * @details Time complexity - O(n), where n is the number of items in the menu.
 */
void Menu::display() const {
    cout << "Menu:\n";
    for (size_t i = 0; i < this->menuItems.size(); ++i) {
        cout << i + 1 << ". " << this->menuItems[i].first << '\n';
    }
    cout << "0. Exit\n";
}
/**
 * @brief Executes the choice of the menu.
 * @details Time complexity - O(1)
 * @param choice The choice of the menu.
 */
void Menu::executeChoice(int choice) const {
    if (choice >= 0 && static_cast<size_t>(choice) <= this->menuItems.size()) {
        if (choice == 0) {
            cout << "Exiting...\n";
        } else {
            cout << "Executing: " << this->menuItems[choice - 1].first << '\n';
            this->menuItems[choice - 1].second();
        }
    } else {
        cout << "Invalid choice. Please try again.\n";
    }
}
/**
 * @brief Runs the menu.
 * @details Time complexity - O(n), where n is the number of items in the menu.
 */
void Menu::run() const {
    int choice;
    do {
        this->display();
        cout << "Enter your choice (0 to exit): ";
        while(!(cin >> choice) || cin.peek() != '\n') {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter an integer: ";
        }
        this->executeChoice(choice);
    } while (choice != 0);
}
/**
 * @brief Prints the maximum flow for a single city or for all cities.
 * @details Time complexity - O(1)
 * @param data The data of the menu.
 */
