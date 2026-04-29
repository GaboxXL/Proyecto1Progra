#include "Planificador.h"

int Planificador::buscarPorId(Equipo** equipos, int cantidad, const string& id) {
    int izquierda = 0;
    int derecha = cantidad - 1;

    while (izquierda <= derecha) {
        int medio = (izquierda + derecha) / 2;
        string idMedio = equipos[medio]->getId();

        if (idMedio == id) {
            return medio;
        } else if (idMedio < id) {
            izquierda = medio + 1;
        } else {
            derecha = medio - 1;
        }
    }

    return -1;
}
void Planificador::quickSortPorId(Equipo** equipos, int inicio, int fin) {
    if (inicio < fin) {
        int pivote = particionPorId(equipos, inicio, fin);

        quickSortPorId(equipos, inicio, pivote - 1);
        quickSortPorId(equipos, pivote + 1, fin);
    }
}
int Planificador::particionPorId(Equipo** equipos, int inicio, int fin) {
    string pivote = equipos[fin]->getId();
    int indiceMenor = inicio - 1;

    for (int actual = inicio; actual < fin; actual++) {
        if (equipos[actual]->getId() <= pivote) {
            indiceMenor++;

            Equipo* temp = equipos[indiceMenor];
            equipos[indiceMenor] = equipos[actual];
            equipos[actual] = temp;
        }
    }

    Equipo* temp = equipos[indiceMenor + 1];
    equipos[indiceMenor + 1] = equipos[fin];
    equipos[fin] = temp;

    return indiceMenor + 1;
}









int PlanificadorQuickSort::particion(Equipo** equipos, int inicio, int fin) {
    double pivote = equipos[fin]->getPrioridad();
    int indiceMenor = inicio - 1;

    for (int actual = inicio; actual < fin; actual++) {
        if (equipos[actual]->getPrioridad() >= pivote) {
            indiceMenor++;

            Equipo* temp = equipos[indiceMenor];
            equipos[indiceMenor] = equipos[actual];
            equipos[actual] = temp;
        }
    }

    Equipo* temp = equipos[indiceMenor + 1];
    equipos[indiceMenor + 1] = equipos[fin];
    equipos[fin] = temp;

    return indiceMenor + 1;
}

void PlanificadorQuickSort::quickSort(Equipo** equipos, int inicio, int fin) {
    if (inicio < fin) {
        int posicionPivote = particion(equipos, inicio, fin);

        quickSort(equipos, inicio, posicionPivote - 1);
        quickSort(equipos, posicionPivote + 1, fin);
    }
}

void PlanificadorQuickSort::ordenar(Equipo** equipos, int cantidad) {
    if (cantidad > 1) {
        quickSort(equipos, 0, cantidad - 1);
    }
}


void PlanificadorMergeSort::merge(Equipo** equipos, int inicio, int medio, int fin) {
    int tamañoIzq = medio - inicio + 1;
    int tamañoDer = fin - medio;

    Equipo** izquierda = new Equipo*[tamañoIzq];
    Equipo** derecha = new Equipo*[tamañoDer];

    for (int i = 0; i < tamañoIzq; i++) {
        izquierda[i] = equipos[inicio + i];
    }

    for (int j = 0; j < tamañoDer; j++) {
        derecha[j] = equipos[medio + 1 + j];
    }

    int i = 0, j = 0;
    int actual = inicio;

    while (i < tamañoIzq && j < tamañoDer) {
        if (izquierda[i]->getPrioridad() >= derecha[j]->getPrioridad()) {
            equipos[actual++] = izquierda[i++];
        } else {
            equipos[actual++] = derecha[j++];
        }
    }

    while (i < tamañoIzq) {
        equipos[actual++] = izquierda[i++];
    }

    while (j < tamañoDer) {
        equipos[actual++] = derecha[j++];
    }

    delete[] izquierda;
    delete[] derecha;
}

void PlanificadorMergeSort::mergeSort(Equipo** equipos, int inicio, int fin) {
    if (inicio < fin) {
        int medio = (inicio + fin) / 2;

        mergeSort(equipos, inicio, medio);
        mergeSort(equipos, medio + 1, fin);

        merge(equipos, inicio, medio, fin);
    }
}

void PlanificadorMergeSort::ordenar(Equipo** equipos, int cantidad) {
    if (cantidad > 1) {
        mergeSort(equipos, 0, cantidad - 1);
    }
}