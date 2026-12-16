#ifndef COMPATIBILIDAD_H
#define COMPATIBILIDAD_H
#include "estructuras.h"
int calcularPorcentaje(const int a[], const int b[]);
int calcularEdad(Usuario usuario);
bool cumpleFiltroEdad(int edadA, Preferencias prefA, int edadB, Preferencias prefB);
int buscarCompatibles(int idUsuario, Resultado lista[], int &cantidadEvaluados);
#endif
