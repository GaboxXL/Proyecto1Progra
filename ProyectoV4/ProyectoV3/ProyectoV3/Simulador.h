#ifndef SIMULADOR_H
#define SIMULADOR_H

#include "Equipo.h"
#include "Tecnicos.h"
#include "Planificador.h"
#include "Impresora.h"
#include "Dia.h"
#include "Excepciones.h"
#include "TiposIncidencia.h"
#include <vector>
#include <random>
using namespace std;

// Simulador ejecuta el ciclo de 30 dias
// Separado de SistemaCentral pa q cada uno se encargue de algo
class Simulador {
private:
    Equipo** equipos;
    int cantidadEquipos;
    Tecnicos* tecnicos[3];
    int cantidadTecnicos;
    Dia* dias[30];
    int totalDias;

    Planificador* planificador;  // Strategy inyectado
    Impresora* impresoraTerminal;
    Impresora* impresoraTxt;

    mt19937 rng; // generador random para incidencias diarias

    void procesarDia(int numDia);
    void generarIncidenciasAleatorias(int numDia);
    void calcularMetricas(Dia* dia);

public:
    //recibe todo pq se encarga de todo digamos xd
    Simulador(Equipo** equipos, int cantidad,
              Tecnicos* tecnicos[], int cantTecnicos,
              Planificador* planificador,
              Impresora* terminal, Impresora* txt);
    ~Simulador();

    void ejecutar(int dias = 30);
};

#endif
