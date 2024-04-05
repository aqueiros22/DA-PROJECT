//
// Created by aqueiros_22 on 04-03-2024.
//

#ifndef PROJETO_CITY_H
#define PROJETO_CITY_H
#include <string>
using namespace std;
/**
 * @brief Class that represents a City, name, id, code, demand and population
 */
class City {
private:
    string city_;
    int id_;
    string code_;
    int demand_;
    int population_;
public:
    City(int id, const string& city, const string& code, double demand, int population);

    int getId() const;
    const string& getCity() const;
    const string& getCode() const;
    double getDemand() const;
    int getPopulation() const;

    void setId(int id);
    void setCity(const string& city);
    void setCode(const string& code);
    void setDemand(double demand);
    void setPopulation(int population);

};


#endif //PROJETO_CITY_H
