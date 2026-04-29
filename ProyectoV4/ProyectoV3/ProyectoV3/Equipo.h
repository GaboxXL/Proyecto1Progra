#ifndef EQUIPO_H
#define EQUIPO_H

#include "Incidencia.h"
#include <string>
#include <sstream>
#include <iostream>
using namespace std;

class Equipo {
protected:
    string id;
    int criticidad;
    int estado;
    Incidencia* incidencias[3];
    int cantidadIncidencias;
    int tiempo_inactivo;
    double prioridad;

public:
    Equipo(const string& id, int estadoInicial = 100);
    virtual ~Equipo();
    //Incidencias
    void agregarIncidencia(Incidencia* inc);
    void limpiarIncidencias();
    void degradar();

    // Calculos — virtual para que derivadas puedan especializar
    virtual double calcularCriticidad();
    virtual double calcularPrioridad();

    // Comportamiento exclusivo que se usará con dynamic_cast
    virtual string getTipoEquipo() const = 0;

    // Getters / Setters
    string getId() const;
    int getEstado() const;
    void setEstado(int e);
    int getTiempoInactivo() const;
    void setTiempoInactivo(int t);
    int getCriticidad() const;
    int getCantidadIncidencias() const;
    double getPrioridad() const;

    virtual string toString() const;
};

#endif
