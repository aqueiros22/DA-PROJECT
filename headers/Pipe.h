//
// Created by aqueiros_22 on 04-03-2024.
//

#ifndef PROJETO_PIPE_H
#define PROJETO_PIPE_H
#include <string>
using namespace std;

class Pipe {
private:
    string servicep_a_;
    string servicep_b_;
    int capacity_;
    bool direction_;
public:
    Pipe(const string& servicepA, const string& servicepB, int capacity, bool direction);

    const string& getServicePointA() const;
    const string& getServicePointB() const;
    int getCapacity() const;
    bool getDirection() const;

    void setServicePointA(const string& servicepA);
    void setServicePointB(const string& servicepB);
    void setCapacity(int capacity);
    void setDirection(bool direction);
};


#endif //PROJETO_PIPE_H
