//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Reservoir.h"

Reservoir::Reservoir(int id, const string& reservoir, const string& municipality, const string& code, const string& maxdelivery)
        : id_(id), reservoir_(reservoir), municipality_(municipality), code_(code), maxdelivery_(maxdelivery) {}

int Reservoir::getId() const {
    return id_;
}

const string& Reservoir::getReservoir() const {
    return reservoir_;
}

const string& Reservoir::getMunicipality() const {
    return municipality_;
}

const string& Reservoir::getCode() const {
    return code_;
}

const string& Reservoir::getMaxDelivery() const {
    return maxdelivery_;
}

void Reservoir::setId(int id) {
    id_ = id;
}

void Reservoir::setReservoir(const string& reservoir) {
    reservoir_ = reservoir;
}

void Reservoir::setMunicipality(const string& municipality) {
    municipality_ = municipality;
}

void Reservoir::setCode(const string& code) {
    code_ = code;
}

void Reservoir::setMaxDelivery(const string& maxdelivery) {
    maxdelivery_ = maxdelivery;
}