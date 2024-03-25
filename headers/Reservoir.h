//
// Created by aqueiros_22 on 04-03-2024.
//

#ifndef PROJETO_RESERVOIR_H
#define PROJETO_RESERVOIR_H
#include <string>
using namespace std;

class Reservoir {
private:
    string reservoir_;
    string municipality_;
    int id_;
    string code_;
    int maxdelivery_;
public:
    Reservoir(int id, const string& reservoir, const string& municipality, const string& code, const int& maxdelivery);

    int getId() const;
    const string& getReservoir() const;
    const string& getMunicipality() const;
    const string& getCode() const;
    const int& getMaxDelivery() const;

    void setId(int id);
    void setReservoir(const string& reservoir);
    void setMunicipality(const string& municipality);
    void setCode(const string& code);
    void setMaxDelivery(const int& maxdelivery);

};


#endif //PROJETO_RESERVOIR_H
