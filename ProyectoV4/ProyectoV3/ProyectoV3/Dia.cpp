#include "Dia.h"

Dia::Dia(int numDia) : numDia(numDia), riesgoGlobal(0), totalIncidenciasActivas(0), promedioEstado(0) {}

int Dia::getNumDia() const { return numDia; }
double Dia::getRiesgoGlobal() const { return riesgoGlobal; }
double Dia::getPromedioEstado() const { return promedioEstado; }
int Dia::getTotalIncidencias() const { return totalIncidenciasActivas; }

void Dia::registrarPrioridad(Equipo* e, double p) { prioridades.push_back({e, p}); }
void Dia::agregarAtendido(Equipo* e) { atendidos.push_back(e); }
void Dia::agregarPendiente(Equipo* e) { pendientes.push_back(e); }

void Dia::setRiesgoGlobal(double r) { riesgoGlobal = r; }
void Dia::setTotalIncidencias(int t) { totalIncidenciasActivas = t; }
void Dia::setPromedioEstado(double p) { promedioEstado = p; }

const vector<pair<Equipo*, double>>& Dia::getPrioridades() const { return prioridades; }
const vector<Equipo*>& Dia::getAtendidos() const { return atendidos; }
const vector<Equipo*>& Dia::getPendientes() const { return pendientes; }
