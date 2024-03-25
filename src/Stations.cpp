//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Stations.h"

Stations::Stations(int id, const string& code) : id_(id), code_(code) {}

int Stations::getId() const {
    return id_;
}

const string& Stations::getCode() const {
    return code_;
}

void Stations::setId(int id) {
    id_ = id;
}

void Stations::setCode(const string& code) {
    code_ = code;
}