#ifndef EQUIPOESTANDAR_H
#define EQUIPOESTANDAR_H

#include "Equipo.h"

// clase derivada
// Equipos estándar con degradacion normal y sin bonificacion de prioridad
class EquipoEstandar : public Equipo {
private:
    int vecesMantenido; // comportamiento exclusivo

public:
    EquipoEstandar(const string& id, int estadoInicial = 100);

    // Comportamiento exclusivo accesible via dynamic_cast
    int getVecesMantenido() const;
    void registrarMantenimiento();
    //el get retorna el tipo del equipo
    string getTipoEquipo() const override;
    //tostring
    string toString() const override;
};

#endif
