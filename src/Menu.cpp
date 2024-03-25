//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Menu.h"

void action1(Data& data) {
    data.printCities(data.getCities());
}

void action2(Data& data) {
    data.printStations(data.getStations());
}
void action3(Data& data) {
    data.printReservoirs(data.getReservoirs());
}
void action4(Data& data) {
    data.printPipes(data.getPipes());
}
void action5(Data& data) {
    string target;

    cout << "Enter the target city code: ";
    cin >> target;
    cout << "Maximum flow from " << " to " << target  << ": " <<
    data.edmondsKarpMaxFlow(data.getGraph(), target) << endl;
}

Menu::Menu() {
    this->addItem("Lista de cidades", [this]() { action1(this->data); });
    this->addItem("Lista de Estações", [this]() { action2(this->data); });
    this->addItem("Lista de Reservatórios", [this]() { action3(this->data); });
    this->addItem("Lista de Pipes", [this]() { action4(this->data); });
    this->addItem("Maxflow", [this]() { action5(this->data); });
    this->addItem("Maxflow to all cities", [this]() { this->data.maxFlowToAllCities(this->data.getGraph()); });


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