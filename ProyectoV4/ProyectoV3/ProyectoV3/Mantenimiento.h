#ifndef MANTENIMIENTO_H
#define MANTENIMIENTO_H

#include "Equipo.h"
#include "Tecnicos.h"
#include "EquipoCritico.h"
#include "EquipoEstandar.h"
#include "Excepciones.h"

class Mantenimiento {
public:
    // Repara un equipo — lanza excepciones si algo es inconsistente
    static void repararEquipo(Equipo* equipo, Tecnicos& tecnico);
};

#endif
