#ifndef EQUIPOCRITICO_H
#define EQUIPOCRITICO_H

#include "Equipo.h"

// Clase derivada concreta 1
// Equipos críticos se degradan más rápido y tienen prioridad base mayor
class EquipoCritico : public Equipo {
private:
    string areaCritica; // comportamiento exclusivo — accesible solo via dynamic_cast

public:
    EquipoCritico(const string& id, const string& area, int estadoInicial = 100);
    //Calculos / degradacion
    double calcularCriticidad() override;
    double calcularPrioridad() override;
    void degradar();

    // Comportamiento exclusivo de esta clase derivada
    string getAreaCritica() const;
    void generarAlerta() const;
    //el get retorna el tipo del equipo
    string getTipoEquipo() const override;
    //tostring
    string toString() const override;
};

#endif
