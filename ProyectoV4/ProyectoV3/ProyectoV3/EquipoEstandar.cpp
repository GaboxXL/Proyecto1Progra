#include "EquipoEstandar.h"
#include <sstream>

EquipoEstandar::EquipoEstandar(const string& id, int estadoInicial)
    : Equipo(id, estadoInicial), vecesMantenido(0) {}

int EquipoEstandar::getVecesMantenido() const {
    return vecesMantenido;
}

void EquipoEstandar::registrarMantenimiento() {
    vecesMantenido++;
}

string EquipoEstandar::getTipoEquipo() const {
    return "Estandar";
}

string EquipoEstandar::toString() const {
    stringstream ss;
    ss << Equipo::toString()
       << "  Mantenimientos: " << vecesMantenido;
    return ss.str();
}
