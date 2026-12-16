#ifndef CUESTIONARIO_H
#define CUESTIONARIO_H

#include "estructuras.h"

void menuCuestionario(int idUsuario);
void registrarCuestionario(int idUsuario);
void consultarCuestionario(int idUsuario);
bool obtenerRespuestas(int idUsuario, Cuestionario &c);
bool tieneCuestionario(int idUsuario);

#endif