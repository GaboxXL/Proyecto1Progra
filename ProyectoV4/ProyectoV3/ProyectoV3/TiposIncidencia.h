#ifndef TIPOS_INCIDENCIA_H
#define TIPOS_INCIDENCIA_H

#include "Incidencia.h"
#include "Equipo.h"



//vamos a meter todo el tipo de incidencias entro de esta vaina pa q no parezca un spaghetti xdd

//check

//poner en .cpp
//Incidencia alta
class IncidenciaAlta : public Incidencia {
public:
    double getPeso() const override;
    string getSeveridad() const override;
    void aplicarImpacto(Equipo& e) override;
};

//Incidencia media
class IncidenciaMedia : public Incidencia {
public:
    double getPeso() const override;
    string getSeveridad() const override;
    void aplicarImpacto(Equipo& e) override;
};

//Incidencia baja
class IncidenciaBaja : public Incidencia {
public:
    double getPeso() const override;
    string getSeveridad() const override;
    void aplicarImpacto(Equipo& e) override;
};


#endif
