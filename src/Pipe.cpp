//
// Created by aqueiros_22 on 04-03-2024.
//

#include "../headers/Pipe.h"

Pipe::Pipe(const string& servicepA, const string& servicepB, double capacity, int direction)
        : servicep_a_(servicepA), servicep_b_(servicepB), capacity_(capacity), direction_(direction) {}

const string& Pipe::getServicePointA() const {
    return servicep_a_;
}

const string& Pipe::getServicePointB() const {
    return servicep_b_;
}

double Pipe::getCapacity() const {
    return capacity_;
}

int Pipe::getDirection() const {
    return direction_;
}

void Pipe::setServicePointA(const string& servicepA) {
    servicep_a_ = servicepA;
}

void Pipe::setServicePointB(const string& servicepB) {
    servicep_b_ = servicepB;
}

void Pipe::setCapacity(double capacity) {
    this->capacity_ = capacity;
}

void Pipe::setDirection(int direction) {
    this->direction_ = direction;
}