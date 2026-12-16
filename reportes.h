#ifndef REPORTES_H
#define REPORTES_H

#include <string>
#include "estructuras.h"

// Funcion recursiva
int sumarPorcentajesRecursivo(
    const Resultado lista[],
    int cantidad,
    int posicion
);

// Funcion de estadisticas
void mostrarEstadisticas(
    const Resultado lista[],
    int cantidad,
    int cantidadEvaluados
);

// Funciones de busqueda secuencial
void buscarUsuarioPorID(int idBuscado);

void buscarUsuarioPorNombre(std::string nombreBuscado);

// Funcion para consultar el historial
void mostrarHistorial();

#endif