#ifndef CUESTIONARIO_H
#define CUESTIONARIO_H

#include "estructuras.h"

bool registrarCuestionario(int idUsuario);
bool consultarCuestionario(int idUsuario);
bool obtenerRespuestas(int idUsuario, Cuestionario &c);
bool tieneCuestionario(int idUsuario);

#endif