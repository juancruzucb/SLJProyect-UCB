// Por que se usa .h?
//Su trabajo es evitar que el contenido de perfiles.h se procese mas de una vez durante la compilacion
//Aquí anunciamos qué funciones existen y cuáles pueden utilizar otros módulos.

#ifndef PERFILES_H   //Si todavia NO esta definido PERFILES_H
#define PERFILES_H    // Definelo

#include "estructuras.h"


void menuPerfil(int idUsuario);
bool tienePerfil(int idUsuario);
void registrarPerfil(int idUsuario);
bool verPerfil(int idUsuario);
bool modificarPerfil(int idUsuario);

#endif // Indica que termina el bloque que comenzo con #ifndef