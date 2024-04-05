//
// Created by aqueiros_22 on 04-03-2024.
//

#ifndef PROJETO_STATIONS_H
#define PROJETO_STATIONS_H

#include <string>
using namespace std;
/**
 * @brief Class that represents a Station, its id and code
 */
class Stations {
private:
    int id_;
    string code_;
public:
    Stations(int id, const string& code);

    int getId() const;
    const string& getCode() const;

    void setId(int id);
    void setCode(const string& code);
};


#endif //PROJETO_STATIONS_H
