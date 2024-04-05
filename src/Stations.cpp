//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Stations.h"
/**
 * @brief Constructor for the Stations class that initializes an object with id and code.
 * @details Time complexity - O(1)
 * @param id The id of the station.
 * @param code The code of the station.
 */
Stations::Stations(int id, const string& code) : id_(id), code_(code) {}
/**
 * @brief Getter for the id of the station.
 * @details Time complexity - O(1)
 * @return The id of the station.
 */
int Stations::getId() const {
    return id_;
}
/**
 * @brief Getter for the code of the station.
 * @details Time complexity - O(1)
 * @return The code of the station.
 */
const string& Stations::getCode() const {
    return code_;
}
/**
 * @brief Setter for the id of the station.
 * @details Time complexity - O(1)
 * @param id The id of the station.
 */
void Stations::setId(int id) {
    id_ = id;
}
/**
 * @brief Setter for the code of the station.
 * @details Time complexity - O(1)
 * @param code The code of the station.
 */
void Stations::setCode(const string& code) {
    code_ = code;
}