//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Pipe.h"
/**
 * @brief Constructor for the Pipe class that initializes an object with service point A, service point B, capacity and direction.
 * @details Time complexity - O(1)
 * @param servicepA The service point A.
 * @param servicepB The service point B.
 * @param capacity The capacity of the pipe.
 * @param direction The direction of the pipe.
 */
Pipe::Pipe(const string& servicepA, const string& servicepB, double capacity, int direction)
        : servicep_a_(servicepA), servicep_b_(servicepB), capacity_(capacity), direction_(direction) {}
/**
 * @brief Getter for the service point A of the pipe.
 * @details Time complexity - O(1)
 * @return The service point A of the pipe.
 */
const string& Pipe::getServicePointA() const {
    return servicep_a_;
}
/**
 * @brief Getter for the service point B of the pipe.
 * @details Time complexity - O(1)
 * @return The service point B of the pipe.
 */
const string& Pipe::getServicePointB() const {
    return servicep_b_;
}
/**
 * @brief Getter for the capacity of the pipe.
 * @details Time complexity - O(1)
 * @return The capacity of the pipe.
 */
double Pipe::getCapacity() const {
    return capacity_;
}
/**
 * @brief Getter for the direction of the pipe.
 * @details Time complexity - O(1)
 * @return The direction of the pipe.
 */
int Pipe::getDirection() const {
    return direction_;
}
/**
 * @brief Setter for the service point A of the pipe.
 * @details Time complexity - O(1)
 * @param servicepA The service point A of the pipe.
 */
void Pipe::setServicePointA(const string& servicepA) {
    servicep_a_ = servicepA;
}
/**
 * @brief Setter for the service point B of the pipe.
 * @details Time complexity - O(1)
 * @param servicepB The service point B of the pipe.
 */
void Pipe::setServicePointB(const string& servicepB) {
    servicep_b_ = servicepB;
}
/**
 * @brief Setter for the capacity of the pipe.
 * @details Time complexity - O(1)
 * @param capacity The capacity of the pipe.
 */
void Pipe::setCapacity(double capacity) {
    this->capacity_ = capacity;
}
/**
 * @brief Setter for the direction of the pipe.
 * @details Time complexity - O(1)
 * @param direction The direction of the pipe.
 */
void Pipe::setDirection(int direction) {
    this->direction_ = direction;
}