#ifndef TECNICOS_H
#define TECNICOS_H

#include <string>
using namespace std;
//tecnicos encargados de arreglar las compus

//check
class Tecnicos {
private:
    string nombre;
    bool disponible;
public:
    Tecnicos(const string& n);
    //gets
    string getNombre() const;
    bool getDisponible() const;
    //modo del tecnico
    void ocupar();
    void liberar();
};

#endif
