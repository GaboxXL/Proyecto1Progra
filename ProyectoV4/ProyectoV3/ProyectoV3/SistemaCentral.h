#ifndef SISTEMACENTRAL_H
#define SISTEMACENTRAL_H

#include "Equipo.h"
#include "Tecnicos.h"
#include "Excepciones.h"
//ahora se encarga SOLO de guardar dato y mantenganlo asi para mantener la responsabilidad unica
// solo registra

class SistemaCentral {
private:
    Equipo* equipos[100]; //puntero base
    int cantidadEquipos;
    Tecnicos* tecnicos[3];
    int cantidadTecnicos;

public:
    SistemaCentral();
    ~SistemaCentral();

    void agregarEquipo(Equipo* e);
    void agregarTecnico(Tecnicos* t);
    //gets
    Equipo** getEquipos();
    int getCantidadEquipos() const;
    Tecnicos** getTecnicos();
    int getCantidadTecnicos() const;

    // busqueda binaria por ID  revisarr
    //int buscarEquipoPorId(const string& id) const;
};

#endif
