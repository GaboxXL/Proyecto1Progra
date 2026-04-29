#include <iostream>
#include <random>
#include "SistemaCentral.h"
#include "Simulador.h"
#include "Planificador.h"
#include "Impresoras.h"
#include "EquipoCritico.h"
#include "EquipoEstandar.h"
#include "TiposIncidencia.h"
#include "Excepciones.h"

using namespace std;

int main() {
    //hacer una clase llamada interfaz pa limpiar el main
    try {

        SistemaCentral sistema;

        //  tecnicos
        Tecnicos tecnicos[3] = {
            Tecnicos("Juan"),
            Tecnicos("Maria"),
            Tecnicos("Carlos")
        };

        for (int i = 0; i < 3; i++) {
            sistema.agregarTecnico(&tecnicos[i]);
        }


        // 3. creacion de 100 equipos (50 criticos, 50 estandar) con incidencias iniciales aleatorias
        mt19937 rng(random_device{}());
        uniform_int_distribution<> estadoDist(50, 100);
        uniform_int_distribution<> incDist(0, 2);   // tipo incidencia
        uniform_int_distribution<> cantDist(0, 2);  // 0, 1 o 2 incidencias iniciales



        string areas[] = {"Redes", "Servidores", "Bases de Datos", "Seguridad", "Computo"};

        for (int i = 0; i < 100; i++) {
            string id = "EQ-" + to_string(i + 1);
            int estadoInicial = estadoDist(rng);

            Equipo* eq = nullptr;

            // Colección polimórfica: mitad críticos, mitad estándar
            if (i < 50) {
                string area = areas[i % 5];
                eq = new EquipoCritico(id, area, estadoInicial);
            } else {
                eq = new EquipoEstandar(id, estadoInicial);
            }

            // Incidencias iniciales aleatorias
            int cant = cantDist(rng);
            for (int j = 0; j < cant; j++) {
                int tipo = incDist(rng);
                Incidencia* inc = nullptr;
                if (tipo == 0) inc = new IncidenciaBaja();
                else if (tipo == 1) inc = new IncidenciaMedia();
                else inc = new IncidenciaAlta();
                eq->agregarIncidencia(inc);
            }

            sistema.agregarEquipo(eq);
        }

        cout << "Sistema inicializado: "
             << sistema.getCantidadEquipos() << " equipos registrados.\n";

        // ================================================
        // 4. PLANIFICADOR — Strategy: QuickSort
        //    (cambiar a PlanificadorMergeSort para alternar)
        // ================================================
        PlanificadorQuickSort planificador;

        // ================================================
        // 5. IMPRESORAS — Template Method: Terminal + Txt
        // ================================================
        ImpresoraTerminal terminal;
        ImpresoraTxt txt("reporte_simulacion.txt");

        // ================================================
        // 6. SIMULADOR — ejecuta 30 días
        // ================================================
        Simulador simulador(
            sistema.getEquipos(),
            sistema.getCantidadEquipos(),
            sistema.getTecnicos(),
            sistema.getCantidadTecnicos(),
            &planificador,
            &terminal,
            &txt
        );

        simulador.ejecutar(30);

        // ================================================
        // 7. BÚSQUEDA BINARIA — ejemplo de uso post-simulación
        // ================================================
        cout << "\n>>> BUSQUEDA DE EQUIPO <<<\n";

        string buscar = "EQ-60";

        // 🔥 ORDENAR POR ID antes de búsqueda binaria
        planificador.quickSortPorId(
            sistema.getEquipos(),
            0,
            sistema.getCantidadEquipos() - 1
        );

        // 🔍 BÚSQUEDA BINARIA
        int idx = planificador.buscarPorId(
            sistema.getEquipos(),
            sistema.getCantidadEquipos(),
            buscar
        );

        if (idx != -1) {
            cout << "Equipo encontrado en indice " << idx << ":\n";
            cout << sistema.getEquipos()[idx]->toString() << "\n";
        } else {
            cout << "Equipo " << buscar << " no encontrado.\n";
        }

        return 0;

    } catch (const ArchivoInvalidoException& e) {
        cerr << e.what() << "\n";
        return 1;

    } catch (const CapacidadSuperadaException& e) {
        cerr << e.what() << "\n";
        return 1;

    } catch (const exception& e) {
        cerr << "Error inesperado: " << e.what() << "\n";
        return 1;
    }
}
