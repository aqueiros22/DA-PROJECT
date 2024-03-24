//
// Created by aqueiros_22 on 04-03-2024.
//

#ifndef PROJETO_MENU_H
#define PROJETO_MENU_H

#include <iostream>
#include <vector>
#include <functional>
#include "../headers/Data.h"

class Menu {
private:
    std::vector<std::pair<std::string, std::function<void()>>> menuItems;
    Data data;
public:
    Menu();
    void addItem(const std::string& label, const std::function<void()>& action);
    void display() const;
    void executeChoice(int choice) const;
    void run() const;

};


#endif //PROJETO_MENU_H
