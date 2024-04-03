//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Menu.h"


void maxflow(Data& data) {
 data.printMaxFlowForEachCity();
}

Menu::Menu() {
    this->addItem("Maxflow", [this]() { maxflow(this->data); });
}

void Menu::addItem(const string& label, const function<void()>& action) {
    this->menuItems.push_back(std::make_pair(label, action));

}

void Menu::display() const {
    cout << "Menu:\n";
    for (size_t i = 0; i < this->menuItems.size(); ++i) {
        cout << i + 1 << ". " << this->menuItems[i].first << '\n';
    }
    cout << "0. Exit\n";
}

void Menu::executeChoice(int choice) const {
    if (choice >= 0 && static_cast<size_t>(choice) <= this->menuItems.size()) {
        if (choice == 0) {
            cout << "Exiting...\n";
        } else {
            cout << "Executing: " << this->menuItems[choice - 1].first << '\n';
            this->menuItems[choice - 1].second(); // Call the corresponding action
        }
    } else {
        cout << "Invalid choice. Please try again.\n";
    }
}

void Menu::run() const {
    int choice;
    do {
        this->display();
        cout << "Enter your choice (0 to exit): ";
        cin >> choice;
        this->executeChoice(choice);
    } while (choice != 0);
}