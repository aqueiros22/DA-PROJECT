//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/City.h"

City::City(int id, const string& city, const string& code, double demand, int population)
        : id_(id), city_(city), code_(code), demand_(demand), population_(population) {}

int City::getId() const {
    return id_;
}

const string& City::getCity() const {
    return city_;
}

const string& City::getCode() const {
    return code_;
}

double City::getDemand() const {
    return demand_;
}

int City::getPopulation() const {
    return population_;
}

void City::setId(int id) {
    id_ = id;
}

void City::setCity(const string& city) {
    city_ = city;
}

void City::setCode(const string& code) {
    code_ = code;
}

void City::setDemand(double demand) {
    demand_ = demand;
}

void City::setPopulation(int population) {
    population_ = population;
}