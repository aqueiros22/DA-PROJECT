//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Reservoir.h"
/**
 * @brief Constructor for the Reservoir class that initializes an object with id, reservoir, municipality, code and maxdelivery.
 * @details Time complexity - O(1)
 * @param id The id of the reservoir.
 * @param reservoir The name of the reservoir.
 * @param municipality The municipality of the reservoir.
 * @param code The code of the reservoir.
 * @param maxdelivery The max delivery of the reservoir.
 */
Reservoir::Reservoir(int id, const string& reservoir, const string& municipality, const string& code, double maxdelivery)
        : id_(id), reservoir_(reservoir), municipality_(municipality), code_(code), maxdelivery_(maxdelivery) {}
/**
 * @brief Getter for the id of the reservoir.
 * @details Time complexity - O(1)
 * @return The id of the reservoir.
 */
int Reservoir::getId() const {
    return id_;
}
/**
 * @brief Getter for the name of the reservoir.
 * @details Time complexity - O(1)
 * @return The name of the reservoir.
 */
const string& Reservoir::getReservoir() const {
    return reservoir_;
}
/**
 * @brief Getter for the municipality of the reservoir.
 * @details Time complexity - O(1)
 * @return The municipality of the reservoir.
 */
const string& Reservoir::getMunicipality() const {
    return municipality_;
}
/**
 * @brief Getter for the code of the reservoir.
 * @details Time complexity - O(1)
 * @return The code of the reservoir.
 */
const string& Reservoir::getCode() const {
    return code_;
}
/**
 * @brief Getter for the max delivery of the reservoir.
 * @details Time complexity - O(1)
 * @return The max delivery of the reservoir.
 */
double Reservoir::getMaxDelivery() const {
    return maxdelivery_;
}
/**
 * @brief Setter for the id of the reservoir.
 * @details Time complexity - O(1)
 * @param id The id of the reservoir.
 */
void Reservoir::setId(int id) {
    id_ = id;
}
/**
 * @brief Setter for the name of the reservoir.
 * @details Time complexity - O(1)
 * @param reservoir The name of the reservoir.
 */
void Reservoir::setReservoir(const string& reservoir) {
    reservoir_ = reservoir;
}
/**
 * @brief Setter for the municipality of the reservoir.
 * @details Time complexity - O(1)
 * @param municipality The municipality of the reservoir.
 */
void Reservoir::setMunicipality(const string& municipality) {
    municipality_ = municipality;
}
/**
 * @brief Setter for the code of the reservoir.
 * @details Time complexity - O(1)
 * @param code The code of the reservoir.
 */
void Reservoir::setCode(const string& code) {
    code_ = code;
}
/**
 * @brief Setter for the max delivery of the reservoir.
 * @details Time complexity - O(1)
 * @param maxdelivery The max delivery of the reservoir.
 */
void Reservoir::setMaxDelivery(double maxdelivery) {
    maxdelivery_ = maxdelivery;
}