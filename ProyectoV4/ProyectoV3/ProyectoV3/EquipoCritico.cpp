#include "EquipoCritico.h"
#include <iostream>
#include <sstream>


EquipoCritico::EquipoCritico(const string& id, const string& area, int estadoInicial)
    : Equipo(id, estadoInicial), areaCritica(area) {}

double EquipoCritico::calcularCriticidad() {
    // equipos criticos tienen multiplicador 1.5x sobre la base
    double base = Equipo::calcularCriticidad();
    criticidad = (int)(base * 1.5);
    return criticidad;
}

double EquipoCritico::calcularPrioridad() {
    double crit = calcularCriticidad();
    // Suma extra de 5 puntos de prioridad base por ser critico
    prioridad = (crit * 0.5)
              + (cantidadIncidencias * 0.3)
              + (tiempo_inactivo * 0.2)
              + 5.0;
    return prioridad;
}

string EquipoCritico::getAreaCritica() const {
    return areaCritica;
}

void EquipoCritico::generarAlerta() const {
    cout << "[ALERTA CRITICA] Equipo " << id
         << " en area " << areaCritica
         << " requiere atencion inmediata. Estado: " << estado << endl;
}

string EquipoCritico::getTipoEquipo() const {
    return "Critico";
}

string EquipoCritico::toString() const {
    stringstream ss;
    ss << Equipo::toString()
       << "  Area: " << areaCritica;
    return ss.str();
}
