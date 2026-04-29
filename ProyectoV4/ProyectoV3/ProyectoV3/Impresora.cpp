#include "Impresora.h"

// Template method: estructura fija, pasos delegados a subclases
void Impresora::imprimirReporte(int numDia,
                                const vector<pair<Equipo*, double>>& prioridades,
                                const vector<Equipo*>& atendidos,
                                const vector<Equipo*>& pendientes,
                                double riesgoGlobal,
                                double promedioEstado,
                                int totalIncidencias) {
    escribirEncabezado(numDia);
    escribirPrioridades(prioridades);
    escribirAtendidos(atendidos);
    escribirPendientes(pendientes);
    escribirMetricas(riesgoGlobal, promedioEstado, totalIncidencias);
    escribirSeparador();
}
