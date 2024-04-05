//
// Created by aqueiros_22 on 04-03-2024.
//

#ifndef PROJETO_MENU_H
#define PROJETO_MENU_H

#include <iostream>
#include <vector>
#include <functional>
#include "../headers/Data.h"
/**
 * @brief Class that serves as a menu for the user to interact with the program
 */
class Menu {
private:
    /*+ @brief Data object that can access all data processed*/
    Data data;
    /*+ @brief Vector of pairs of strings and functions that represent the menu items and their actions*/
    std::vector<std::pair<std::string, std::function<void()>>> menuItems;
public:
    Menu();
    void addItem(const std::string& label, const std::function<void()>& action);
    void display() const;
    void executeChoice(int choice) const;
    void run() const;

};


#endif //PROJETO_MENU_H
