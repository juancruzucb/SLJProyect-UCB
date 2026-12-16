#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

struct Usuario {
    int idUsuario;
    char nombre[40];
    char apellido[40];
    char nombreUsuario[30];
    char contrasena[30];
    int diaNacimiento;
    int mesNacimiento;
    int anioNacimiento;
    int edad;
    char igusuario[20];
    bool eliminado;
};


struct Perfil{
    int idUsuario;
    char descripcion[121];
    int intereses[3];
    int cantidadIntereses;
    bool eliminado;
};



struct Preferencias{
    int idUsuario;
    int edadMinima;
    int edadMaxima;
    bool eliminado;
};



struct Cuestionario{
    int idUsuario;
    int respuestas[10];
    bool eliminado;
};


struct Resultado {
    int idUsuario;
    int porcentaje;
    bool eliminado;
};

#endif