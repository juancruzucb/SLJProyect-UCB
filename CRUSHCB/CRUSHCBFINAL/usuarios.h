#ifndef USUARIOS_H
#define USUARIOS_H
#include "estructuras.h"


int registrarUsuario();
int iniciarSesion();

bool menuMiCuenta(int idUsuario);
bool eliminarCuenta(int idUsuario);


#endif