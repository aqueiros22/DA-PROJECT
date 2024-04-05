//
// Created by aqueiros_22 on 04-03-2024.
//

#ifndef PROJETO_PIPE_H
#define PROJETO_PIPE_H
#include <string>
using namespace std;
/**
 * @brief Class that represents a Pipe, service point A and B, capacity and direction
 */
class Pipe {
private:
    string servicep_a_;
    string servicep_b_;
    double capacity_;
    int direction_;
public:
    Pipe(const string& servicepA, const string& servicepB, double capacity, int direction);

    const string& getServicePointA() const;
    const string& getServicePointB() const;
    double getCapacity() const;
    int getDirection() const;

    void setServicePointA(const string& servicepA);
    void setServicePointB(const string& servicepB);
    void setCapacity(double capacity);
    void setDirection(int direction);
};


#endif //PROJETO_PIPE_H
