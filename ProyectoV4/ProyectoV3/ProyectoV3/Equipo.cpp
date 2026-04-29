#include "Equipo.h"

Equipo::Equipo(const string& id, int estadoInicial) {
    this->id = id;
    this->estado = estadoInicial;
    this->criticidad = 0;
    this->cantidadIncidencias = 0;
    this->tiempo_inactivo = 0;
    this->prioridad = 0.0;
    for (int i = 0; i < 3; i++) incidencias[i] = nullptr;
}

Equipo::~Equipo() {
    limpiarIncidencias();
}

void Equipo::agregarIncidencia(Incidencia* inc) {
    if (cantidadIncidencias < 3) {
        incidencias[cantidadIncidencias++] = inc;
    }
}

void Equipo::limpiarIncidencias() {
    for (int i = 0; i < cantidadIncidencias; i++) {
        if (incidencias[i] != nullptr) {
            delete incidencias[i];
            incidencias[i] = nullptr;
        }
    }
    cantidadIncidencias = 0;
}

void Equipo::degradar() {
    // Aplicar impacto de cada incidencia activa
    for (int i = 0; i < cantidadIncidencias; i++) {
        if (incidencias[i] != nullptr) {
            incidencias[i]->aplicarImpacto(*this);
        }
    }
    tiempo_inactivo++;
    if (estado < 0) estado = 0;
}

double Equipo::calcularCriticidad() {
    double total = 0;
    for (int i = 0; i < cantidadIncidencias; i++) {
        if (incidencias[i] != nullptr) {
            total += incidencias[i]->getPeso() * 10.0;
        }
    }
    criticidad = (int)total;
    return total;
}

double Equipo::calcularPrioridad() {
    double crit = calcularCriticidad();
    prioridad = (crit * 0.5)
              + (cantidadIncidencias * 0.3)
              + (tiempo_inactivo * 0.2);
    return prioridad;
}

string Equipo::getId() const { return id; }
int Equipo::getEstado() const { return estado; }
void Equipo::setEstado(int e) { estado = e; }
int Equipo::getTiempoInactivo() const { return tiempo_inactivo; }
void Equipo::setTiempoInactivo(int t) { tiempo_inactivo = t; }
int Equipo::getCriticidad() const { return criticidad; }
int Equipo::getCantidadIncidencias() const { return cantidadIncidencias; }
double Equipo::getPrioridad() const { return prioridad; }

string Equipo::toString() const {
    stringstream ss;
    ss << "[" << getTipoEquipo() << "] " << id
       << "  Estado: " << estado
       << "  Criticidad: " << criticidad
       << "  Incidencias: " << cantidadIncidencias
       << "  Inactivo: " << tiempo_inactivo
       << "  Prioridad: " << prioridad;
    return ss.str();
}
