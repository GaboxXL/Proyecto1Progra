#include "Simulador.h"
#include "Mantenimiento.h"
#include <iostream>

Simulador::Simulador(Equipo** equipos, int cantidad,
                     Tecnicos* tecs[], int cantTecnicos,
                     Planificador* planificador,
                     Impresora* terminal, Impresora* txt)
    : equipos(equipos), cantidadEquipos(cantidad),
      cantidadTecnicos(cantTecnicos), totalDias(0),
      planificador(planificador),
      impresoraTerminal(terminal), impresoraTxt(txt),
      rng(random_device{}())
{
    for (int i = 0; i < cantTecnicos && i < 3; i++) tecnicos[i] = tecs[i];
    for (int i = 0; i < 30; i++) dias[i] = nullptr;
}

Simulador::~Simulador() {
    for (int i = 0; i < totalDias; i++) {
        delete dias[i];
        dias[i] = nullptr;
    }
}

void Simulador::generarIncidenciasAleatorias(int numDia) {
    // Máximo 3 incidencias nuevas en total por día distribuidas aleatoriamente
    uniform_int_distribution<> equipoDist(0, cantidadEquipos - 1);
    uniform_int_distribution<> tipoDist(0, 2);

    int nuevas = 0;
    int intentos = 0;

    while (nuevas < 3 && intentos < cantidadEquipos) {
        int idx = equipoDist(rng);
        intentos++;

        // Solo agrega si el equipo tiene espacio (máx 3 incidencias)
        if (equipos[idx]->getCantidadIncidencias() < 3) {
            int tipo = tipoDist(rng);
            Incidencia* inc = nullptr;
            if (tipo == 0) inc = new IncidenciaBaja();
            else if (tipo == 1) inc = new IncidenciaMedia();
            else inc = new IncidenciaAlta();

            equipos[idx]->agregarIncidencia(inc);
            nuevas++;
        }
    }
}

void Simulador::calcularMetricas(Dia* dia) {
    double sumaEstado = 0;
    int totalInc = 0;
    for (int i = 0; i < cantidadEquipos; i++) {
        sumaEstado += equipos[i]->getEstado();
        totalInc += equipos[i]->getCantidadIncidencias();
    }
    double promedio = sumaEstado / cantidadEquipos;
    double riesgo = totalInc * 0.5 + (100.0 - promedio) * 0.5;

    dia->setPromedioEstado(promedio);
    dia->setTotalIncidencias(totalInc);
    dia->setRiesgoGlobal(riesgo);
}

void Simulador::procesarDia(int numDia) {
    Dia* dia = new Dia(numDia);

    // 1. Generar incidencias aleatorias (máx 3 nuevas en el sistema)
    generarIncidenciasAleatorias(numDia);

    // 2. Degradar todos los equipos
    for (int i = 0; i < cantidadEquipos; i++) {
        equipos[i]->degradar();
    }

    // 3. Calcular prioridad de cada equipo
    for (int i = 0; i < cantidadEquipos; i++) {
        double p = equipos[i]->calcularPrioridad();
        dia->registrarPrioridad(equipos[i], p);
    }

    // 4. Ordenar con la estrategia inyectada (QuickSort o MergeSort)
    planificador->ordenar(equipos, cantidadEquipos);

    // 5. Seleccionar y atender top 3
    int atendidos = 0;
    for (int i = 0; i < cantidadEquipos && atendidos < 3; i++) {
        if (equipos[i]->getCantidadIncidencias() > 0) {
            // Buscar técnico disponible
            for (int t = 0; t < cantidadTecnicos; t++) {
                if (tecnicos[t]->getDisponible()) {
                    try {
                        Mantenimiento::repararEquipo(equipos[i], *tecnicos[t]);
                        dia->agregarAtendido(equipos[i]);
                        atendidos++;
                    } catch (const OperacionInconsistenteException& ex) {
                        cerr << "  [WARN] " << ex.what() << "\n";
                    }
                    break;
                }
            }
        }
    }

    // 6. Registrar pendientes (sin atención hoy)
    for (int i = atendidos; i < cantidadEquipos; i++) {
        dia->agregarPendiente(equipos[i]);
    }

    // 7. Calcular métricas globales
    calcularMetricas(dia);

    // 8. Guardar día
    if (totalDias < 30) {
        dias[totalDias++] = dia;
    }

    // 9. Imprimir reporte — polimorfismo real: sistema no sabe si es terminal o txt
    auto& prios = dia->getPrioridades();
    auto& atend = dia->getAtendidos();
    auto& pend  = dia->getPendientes();

    impresoraTerminal->imprimirReporte(numDia, prios, atend, pend,
        dia->getRiesgoGlobal(), dia->getPromedioEstado(), dia->getTotalIncidencias());

    impresoraTxt->imprimirReporte(numDia, prios, atend, pend,
        dia->getRiesgoGlobal(), dia->getPromedioEstado(), dia->getTotalIncidencias());
}

void Simulador::ejecutar(int dias) {
    cout << "\n>>> INICIANDO SIMULACION DE " << dias << " DIAS <<<\n";
    cout << ">>> Algoritmo: " << planificador->getNombre() << " <<<\n\n";

    for (int i = 0; i < dias && i < 30; i++) {
        procesarDia(i + 1);
    }

    cout << "\n>>> SIMULACION COMPLETADA <<<\n";
    cout << ">>> Dias simulados: " << totalDias << "\n";
}
