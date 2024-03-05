//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Pipe.h"

Pipe::Pipe(const string& servicepA, const string& servicepB, int capacity, bool direction)
        : servicep_a_(servicepA), servicep_b_(servicepB), capacity_(capacity), direction_(direction) {}

const string& Pipe::getServicePointA() const {
    return servicep_a_;
}

const string& Pipe::getServicePointB() const {
    return servicep_b_;
}

int Pipe::getCapacity() const {
    return capacity_;
}

bool Pipe::getDirection() const {
    return direction_;
}

void Pipe::setServicePointA(const string& servicepA) {
    servicep_a_ = servicepA;
}

void Pipe::setServicePointB(const string& servicepB) {
    servicep_b_ = servicepB;
}

void Pipe::setCapacity(int capacity) {
    this->capacity_ = capacity;
}

void Pipe::setDirection(bool direction) {
    this->direction_ = direction;
}