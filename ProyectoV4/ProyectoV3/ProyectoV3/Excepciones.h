#ifndef EXCEPCIONES_H
#define EXCEPCIONES_H

#include <stdexcept>
#include <string>
using namespace std;

// Archivo inválido (no se puede abrir)
class ArchivoInvalidoException : public runtime_error {
public:
    explicit ArchivoInvalidoException(const string& archivo)
        : runtime_error("ERROR: No se pudo abrir el archivo -> " + archivo) {}
};

// Formato de datos inválido al cargar
class FormatoInvalidoException : public runtime_error {
public:
    explicit FormatoInvalidoException(const string& linea)
        : runtime_error("ERROR: Formato invalido en linea -> " + linea) {}
};

// Operación inconsistente (ej: reparar equipo sin técnico)
class OperacionInconsistenteException : public runtime_error {
public:
    explicit OperacionInconsistenteException(const string& detalle)
        : runtime_error("ERROR: Operacion inconsistente -> " + detalle) {}
};

// Capacidad máxima superada
class CapacidadSuperadaException : public runtime_error {
public:
    explicit CapacidadSuperadaException(const string& detalle)
        : runtime_error("ERROR: Capacidad superada -> " + detalle) {}
};

#endif
