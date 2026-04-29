#ifndef INCIDENCIA_H
#define INCIDENCIA_H

#include <string>
using namespace std;
//gabo acuerdese de poner lo q hace cada vaina
// forward declaration para romper dependencia mutua con Equipo
class Equipo;

// clase abstracta base
class Incidencia {
public:
    virtual double getPeso() const = 0;
    virtual string getSeveridad() const = 0;
    virtual void aplicarImpacto(Equipo& e) = 0;
    virtual ~Incidencia() = default;
};

#endif
