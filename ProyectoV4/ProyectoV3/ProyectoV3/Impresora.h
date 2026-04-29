#ifndef IMPRESORA_H
#define IMPRESORA_H

#include <string>
#include <vector>
using namespace std;

// Forward declaration
class Equipo;


class Impresora {
public:
    virtual ~Impresora() = default;

    // Template method: estructura fija del reporte
    void imprimirReporte(int numDia,
                         const vector<pair<Equipo*, double>>& prioridades,
                         const vector<Equipo*>& atendidos,
                         const vector<Equipo*>& pendientes,
                         double riesgoGlobal,
                         double promedioEstado,
                         int totalIncidencias);

protected:
    // Pasos que cada subclase implementa
    virtual void escribirEncabezado(int numDia) = 0;
    virtual void escribirPrioridades(const vector<pair<Equipo*, double>>& prioridades) = 0;
    virtual void escribirAtendidos(const vector<Equipo*>& atendidos) = 0;
    virtual void escribirPendientes(const vector<Equipo*>& pendientes) = 0;
    virtual void escribirMetricas(double riesgoGlobal, double promedioEstado, int totalIncidencias) = 0;
    virtual void escribirSeparador() = 0;
};

#endif
