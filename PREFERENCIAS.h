#ifndef PREFERENCIAS_H
#define PREFERENCIAS_H

#include "estructuras.h"

bool registrarPreferencias(int idUsuario);
bool modificarPreferencias(int idUsuario);
bool obtenerPreferencias(int idUsuario, Preferencias &p);
bool tienePreferencias(int idUsuario);

#endif