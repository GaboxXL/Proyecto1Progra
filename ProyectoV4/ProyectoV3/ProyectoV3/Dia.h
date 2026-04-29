#ifndef DIA_H
#define DIA_H

#include <string>
#include <vector>
#include "Equipo.h"
using namespace std;

// Dia se usa para simular lo que paso durante un dia de la simulacion
class Dia {
private:
    int numDia;
    vector<pair<Equipo*, double>> prioridades;
    vector<Equipo*> atendidos;
    vector<Equipo*> pendientes;
    double riesgoGlobal;
    int totalIncidenciasActivas;
    double promedioEstado;

public:
    Dia(int numDia);
    //gets
    int getNumDia() const;
    double getRiesgoGlobal() const;
    double getPromedioEstado() const;
    int getTotalIncidencias() const;
    //modificaciones al vector de equipos
    void registrarPrioridad(Equipo* e, double p);
    void agregarAtendido(Equipo* e);
    void agregarPendiente(Equipo* e);
    //sets
    void setRiesgoGlobal(double r);
    void setTotalIncidencias(int t);
    void setPromedioEstado(double p);
    //gets vector
    const vector<pair<Equipo*, double>>& getPrioridades() const;
    const vector<Equipo*>& getAtendidos() const;
    const vector<Equipo*>& getPendientes() const;
};

#endif
