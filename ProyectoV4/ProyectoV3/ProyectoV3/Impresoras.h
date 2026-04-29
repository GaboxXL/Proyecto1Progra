#ifndef IMPRESORAS_H
#define IMPRESORAS_H

#include "Impresora.h"
#include "Equipo.h"
#include "Excepciones.h"
#include <iostream>
#include <fstream>
#include <iomanip>


// Impresora a Terminal (consola)

class ImpresoraTerminal : public Impresora {
protected:
    void escribirEncabezado(int numDia) override {
        cout << "\n========================\n";
        cout << "  DIA " << numDia << "\n";
        cout << "========================\n";
    }

    void escribirPrioridades(const vector<pair<Equipo*, double>>& prioridades) override {
        cout << "\n[TOP PRIORIDADES]\n";
        int mostrar = min((int)prioridades.size(), 10);
        for (int i = 0; i < mostrar; i++) {
            cout << "  " << prioridades[i].first->getId()
                 << " (" << prioridades[i].first->getTipoEquipo() << ")"
                 << " -> " << fixed << setprecision(2) << prioridades[i].second << "\n";
        }
    }

    void escribirAtendidos(const vector<Equipo*>& atendidos) override {
        cout << "\n[ATENDIDOS HOY]\n";
        for (auto* e : atendidos) {
            cout << "  -> " << e->getId()
                 << " | Estado: " << e->getEstado() << "\n";
        }
    }

    void escribirPendientes(const vector<Equipo*>& pendientes) override {
        cout << "\n[BACKLOG PENDIENTE]: " << pendientes.size() << " equipos\n";
    }

    void escribirMetricas(double riesgoGlobal, double promedioEstado, int totalIncidencias) override {
        string nivel = riesgoGlobal > 60 ? "ALTO" : riesgoGlobal > 30 ? "MEDIO" : "BAJO";
        cout << "\n[METRICAS]\n";
        cout << "  Riesgo global : " << fixed << setprecision(2) << riesgoGlobal
             << " (" << nivel << ")\n";
        cout << "  Promedio estado: " << promedioEstado << "\n";
        cout << "  Total incidencias activas: " << totalIncidencias << "\n";
    }

    void escribirSeparador() override {
        cout << "------------------------\n";
    }
};


// Impresora a archivo TXT

class ImpresoraTxt : public Impresora {
private:
    string nombreArchivo;
    ofstream archivo;

    void abrirArchivo() {
        archivo.open(nombreArchivo, ios::app);
        if (!archivo.is_open()) {
            throw ArchivoInvalidoException(nombreArchivo);
        }
    }

public:
    explicit ImpresoraTxt(const string& nombre) : nombreArchivo(nombre) {}

    ~ImpresoraTxt() {
        if (archivo.is_open()) archivo.close();
    }

protected:
    void escribirEncabezado(int numDia) override {
        abrirArchivo();
        archivo << "\n========================\n";
        archivo << "  DIA " << numDia << "\n";
        archivo << "========================\n";
    }

    void escribirPrioridades(const vector<pair<Equipo*, double>>& prioridades) override {
        archivo << "\n[TOP PRIORIDADES]\n";
        for (auto& p : prioridades) {
            archivo << "  " << p.first->getId()
                    << " (" << p.first->getTipoEquipo() << ")"
                    << " -> " << fixed << setprecision(2) << p.second << "\n";
        }
    }

    void escribirAtendidos(const vector<Equipo*>& atendidos) override {
        archivo << "\n[ATENDIDOS HOY]\n";
        for (auto* e : atendidos) {
            archivo << "  -> " << e->getId()
                    << " | Estado: " << e->getEstado() << "\n";
        }
    }

    void escribirPendientes(const vector<Equipo*>& pendientes) override {
        archivo << "\n[BACKLOG PENDIENTE]: " << pendientes.size() << " equipos\n";
    }

    void escribirMetricas(double riesgoGlobal, double promedioEstado, int totalIncidencias) override {
        string nivel = riesgoGlobal > 60 ? "ALTO" : riesgoGlobal > 30 ? "MEDIO" : "BAJO";
        archivo << "\n[METRICAS]\n";
        archivo << "  Riesgo global : " << fixed << setprecision(2) << riesgoGlobal
                << " (" << nivel << ")\n";
        archivo << "  Promedio estado: " << promedioEstado << "\n";
        archivo << "  Total incidencias activas: " << totalIncidencias << "\n";
    }

    void escribirSeparador() override {
        archivo << "------------------------\n";
        if (archivo.is_open()) {
            archivo.close();
        }
    }
};

#endif
