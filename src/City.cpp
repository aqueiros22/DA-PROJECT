//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/City.h"
/**
 * @brief Constructor for the City class that initializes an object with id, name, code, demand and population.
 * @details Time complexity - O(1)
 * @param id The id of the city.
 * @param city The name of city.
 * @param code The code of the city.
 * @param demand The demand of the city.
 * @param population The population of the city.
 */
City::City(int id, const string& city, const string& code, double demand, int population)
        : id_(id), city_(city), code_(code), demand_(demand), population_(population) {}
/**
 * @brief Getter for the id of the city.
 * @details Time complexity - O(1)
 * @return The id of the city.
 */
int City::getId() const {
    return id_;
}
/**
 * @brief Getter for the name of the city.
 * @details Time complexity - O(1)
 * @return The name of the city.
 */
const string& City::getCity() const {
    return city_;
}
/**
 * @brief Getter for the code of the city.
 * @details Time complexity - O(1)
 * @return The code of the city.
 */
const string& City::getCode() const {
    return code_;
}
/**
 * @brief Getter for the demand of the city.
 * @details Time complexity - O(1)
 * @return The demand of the city.
 */
double City::getDemand() const {
    return demand_;
}
/**
 * @brief Getter for the population of the city.
 * @details Time complexity - O(1)
 * @return The population of the city.
 */
int City::getPopulation() const {
    return population_;
}
/**
 * @brief Setter for the id of the city.
 * @details Time complexity - O(1)
 * @param id The id of the city.
 */
void City::setId(int id) {
    id_ = id;
}
/**
 * @brief Setter for the name of the city.
 * @details Time complexity - O(1)
 * @param city The name of the city.
 */
void City::setCity(const string& city) {
    city_ = city;
}
/**
 * @brief Setter for the code of the city.
 * @details Time complexity - O(1)
 * @param code The code of the city.
 */
void City::setCode(const string& code) {
    code_ = code;
}
/**
 * @brief Setter for the demand of the city.
 * @details Time complexity - O(1)
 * @param demand The demand of the city.
 */
void City::setDemand(double demand) {
    demand_ = demand;
}
/**
 * @brief Setter for the population of the city.
 * @details Time complexity - O(1)
 * @param population The population of the city.
 */
void City::setPopulation(int population) {
    population_ = population;
}