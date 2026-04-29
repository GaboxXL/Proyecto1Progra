//
// Created by mcmar on 29/4/2026.
//
#include "TiposIncidencia.h"

#include "Incidencia.h"
#include "Equipo.h"

// =======================
// INCIDENCIA ALTA
// =======================
double IncidenciaAlta::getPeso() const {
    return 3.0;
}

string IncidenciaAlta::getSeveridad() const {
    return "ALTA";
}

void IncidenciaAlta::aplicarImpacto(Equipo& e) {
    e.setEstado(e.getEstado() - 5);
}

// =======================
// INCIDENCIA MEDIA
// =======================
double IncidenciaMedia::getPeso() const {
    return 2.0;
}

string IncidenciaMedia::getSeveridad() const {
    return "MEDIA";
}

void IncidenciaMedia::aplicarImpacto(Equipo& e) {
    e.setEstado(e.getEstado() - 3);
}

// =======================
// INCIDENCIA BAJA
// =======================
double IncidenciaBaja::getPeso() const {
    return 1.0;
}

string IncidenciaBaja::getSeveridad() const {
    return "BAJA";
}

void IncidenciaBaja::aplicarImpacto(Equipo& e) {
    e.setEstado(e.getEstado() - 1);
}