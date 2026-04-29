#ifndef PLANIFICADOR_H
#define PLANIFICADOR_H

#include "Equipo.h"




// PATRÓN STRATEGY — Planificador de mantenimiento
// Permite intercambiar el algoritmo de ordenamiento/priorización
// sin modificar SistemaCentral ni Simulador

//ya clase abstracta
class Planificador {
public:
    virtual ~Planificador() = default;

    // Ordena el arreglo de equipos según la estrategia definida
    virtual void ordenar(Equipo** equipos, int cantidad) = 0;

    // Búsqueda binaria por ID (requiere arreglo ordenado por ID)
    //Todo lo de busqueda binaria
    virtual int buscarPorId(Equipo** equipos, int cantidad, const string& id);
    void quickSortPorId(Equipo** equipos, int inicio, int fin);
    int particionPorId(Equipo** equipos, int inicio, int fin);

    virtual string getNombre() const = 0;
};

class PlanificadorQuickSort : public Planificador {
private:
    void quickSort(Equipo** equipos, int inicio, int fin);
    int particion(Equipo** equipos, int inicio, int fin);

public:
    void ordenar(Equipo** equipos, int cantidad) override;
    string getNombre() const override { return "QuickSort por Prioridad"; }
};

class PlanificadorMergeSort : public Planificador {
private:
    void mergeSort(Equipo** equipos, int inicio, int fin);
    void merge(Equipo** equipos, int inicio, int medio, int fin);

public:
    void ordenar(Equipo** equipos, int cantidad) override;
    string getNombre() const override { return "MergeSort por Prioridad"; }
};

#endif
