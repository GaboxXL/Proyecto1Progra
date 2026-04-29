#include "Mantenimiento.h"
#include <iostream>

void Mantenimiento::repararEquipo(Equipo* equipo, Tecnicos& tecnico) {

    // Excepción: técnico no disponible
    if (!tecnico.getDisponible()) {
        throw OperacionInconsistenteException(
            "Tecnico " + tecnico.getNombre() + " no esta disponible");
    }

    // Excepción: equipo sin incidencias no necesita reparación
    if (equipo->getCantidadIncidencias() == 0) {
        throw OperacionInconsistenteException(
            "Equipo " + equipo->getId() + " no tiene incidencias activas");
    }

    tecnico.ocupar();

    cout << "  Tecnico " << tecnico.getNombre()
         << " reparando " << equipo->getId() << "...\n";

    // Limpiar incidencias y restaurar estado
    equipo->limpiarIncidencias();
    int nuevoEstado = equipo->getEstado() + 20;
    equipo->setEstado(nuevoEstado > 100 ? 100 : nuevoEstado);
    equipo->setTiempoInactivo(0);


    // DOWNCASTING SEGURO con dynamic_cast
    // Accede a comportamiento exclusivo de cada clase derivada
    EquipoCritico* critico = dynamic_cast<EquipoCritico*>(equipo);
    if (critico != nullptr) {
        critico->generarAlerta(); // comportamiento exclusivo de EquipoCritico
    }

    EquipoEstandar* estandar = dynamic_cast<EquipoEstandar*>(equipo);
    if (estandar != nullptr) {
        estandar->registrarMantenimiento(); // comportamiento exclusivo de EquipoEstandar
    }

    cout << "  Reparacion completada. Nuevo estado: " << equipo->getEstado() << "\n";

    tecnico.liberar();
}
