#include "Tecnicos.h"

//check
Tecnicos::Tecnicos(const string& n) : nombre(n), disponible(true) {}

string Tecnicos::getNombre() const { return nombre; }
bool Tecnicos::getDisponible() const { return disponible; }

void Tecnicos::ocupar() { disponible = false; }
void Tecnicos::liberar() { disponible = true; }
