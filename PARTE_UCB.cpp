#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

struct Perfil
{
    int idUsuario;
    char descripcion[121];
    int intereses[3];
    int cantidadIntereses;
    bool eliminado;
};

struct Preferencias
{
    int idUsuario;
    int edadMinima;
    int edadMaxima;
    bool eliminado;
};

struct Cuestionario
{
    int idUsuario;
    int respuestas[10];
    bool eliminado;
};

#endif