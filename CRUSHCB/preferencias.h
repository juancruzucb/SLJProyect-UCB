#ifndef PREFERENCIAS_H
#define PREFERENCIAS_H
#include "estructuras.h"

void menupreferencias(int idUsuario);
void registrarPreferencias(int idUsuario);
void verPreferencias(int idUsuario);
bool tienePreferencias (int idUsuario);
bool obtenerPreferencias(int idUsuario, Preferencias &p);
void modificarPreferencias(int idUsuario);

#endif