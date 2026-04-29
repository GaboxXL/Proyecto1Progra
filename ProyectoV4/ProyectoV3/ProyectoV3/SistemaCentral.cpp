#include "SistemaCentral.h"
#include <iostream>

SistemaCentral::SistemaCentral() : cantidadEquipos(0), cantidadTecnicos(0) {
    //llena vacio pa q no explote debe ser nullptr recuerden
    for (int i = 0; i < 100; i++) equipos[i] = nullptr;
    for (int i = 0; i < 3; i++) tecnicos[i] = nullptr;
}

SistemaCentral::~SistemaCentral() {
    // solo borra equipos
    for (int i = 0; i < cantidadEquipos; i++) {
        delete equipos[i];
        equipos[i] = nullptr;
    }
}

//verificar q funcione  seh
void SistemaCentral::agregarEquipo(Equipo* e) {
    if (cantidadEquipos >= 100) {
        throw CapacidadSuperadaException("maximo de 100 equipos alcanzado");
    }
    equipos[cantidadEquipos++] = e;
}
//verificar q funcione plis  seh
void SistemaCentral::agregarTecnico(Tecnicos* t) {
    if (cantidadTecnicos >= 3) {
        throw CapacidadSuperadaException("maximo de 3 tecnicos alcanzado");
    }
    tecnicos[cantidadTecnicos++] = t;
}

Equipo** SistemaCentral::getEquipos() { return equipos; }
int SistemaCentral::getCantidadEquipos() const { return cantidadEquipos; }
Tecnicos** SistemaCentral::getTecnicos() { return tecnicos; }
int SistemaCentral::getCantidadTecnicos() const { return cantidadTecnicos; }

// Busqueda binaria por ID
//verificar q funcione plis
/*int SistemaCentral::buscarEquipoPorId(const string& id) const {

    int menor = 0;
    int mayor = cantidadEquipos - 1;
    while (menor <= mayor) {
        int mitad = (menor + mayor) / 2;

        string midId = equipos[mitad]->getId();
        if (midId == id) return mitad;
        else if (midId < id) menor = mitad + 1;
        else mayor = mitad - 1;
    }
    return -1;
}*/
