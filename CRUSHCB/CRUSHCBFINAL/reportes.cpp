
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <iomanip>

#include "reportes.h"
#include "estructuras.h"
#include "constantes.h"
#include "utilidades.h"

using namespace std;


// CONTRASENA DEL ADMINISTRADOR

const char CLAVE_ADMIN[] = "pepitoperez123";


// LISTA DE INTERESES

string ListaInteresesReportes[8] = {
    "Musica",
    "Deportes",
    "Viajes",
    "Lectura",
    "Cine",
    "Tecnologia",
    "Arte",
    "Naturaleza"
};


// AUTENTICAR ADMINISTRADOR

bool autenticarAdministrador()
{
    char clave[50];

    cout << "\n========== ACCESO ADMINISTRADOR ==========\n";
    cout << "Ingrese la contrasena: ";
    cin.getline(clave, 50);

    bool acceso = false;

    if (strcmp(clave, CLAVE_ADMIN) == 0)
    {
        cout << "\nAcceso autorizado.\n";
        acceso = true;
    }
    else
    {
        cout << "\nContrasena incorrecta. Acceso denegado.\n";
    }

    return acceso;
}


// ESTADISTICAS GENERALES Y LISTA DE USUARIOS

void mostrarEstadisticas()
{
    Usuario usuario;

    int totalUsuarios = 0;
    int usuariosActivos = 0;
    int usuariosEliminados = 0;

    int grupo1 = 0;
    int grupo2 = 0;
    int grupo3 = 0;

    ifstream archivo(ARCHIVO_USUARIOS, ios::binary);

    if (archivo.is_open())
    {
        while (archivo.read((char*)&usuario, sizeof(Usuario)))
        {
            totalUsuarios++;

            if (usuario.eliminado == false)
            {
                usuariosActivos++;

                if (usuario.edad >= 18 && usuario.edad <= 21)
                {
                    grupo1++;
                }
                else if (usuario.edad >= 22 && usuario.edad <= 25)
                {
                    grupo2++;
                }
                else if (usuario.edad >= 26 && usuario.edad <= 30)
                {
                    grupo3++;
                }
            }
            else
            {
                usuariosEliminados++;
            }
        }

        archivo.close();

        cout << "\n========== ESTADISTICAS GENERALES ==========\n";

        cout << "\nTotal de usuarios registrados: "
             << totalUsuarios << endl;

        cout << "Usuarios activos: "
             << usuariosActivos << endl;

        cout << "Usuarios eliminados: "
             << usuariosEliminados << endl;


        // PORCENTAJES DE EDAD

        cout << "\n========== RANGOS DE EDAD ==========\n";

        if (usuariosActivos > 0)
        {
            double porcentaje1 = (grupo1 * 100.0) / usuariosActivos;
            double porcentaje2 = (grupo2 * 100.0) / usuariosActivos;
            double porcentaje3 = (grupo3 * 100.0) / usuariosActivos;

            cout << fixed << setprecision(2);

            cout << "18 a 21 anios: "
                 << grupo1 << " usuarios ("
                 << porcentaje1 << "%)" << endl;

            cout << "22 a 25 anios: "
                 << grupo2 << " usuarios ("
                 << porcentaje2 << "%)" << endl;

            cout << "26 a 30 anios: "
                 << grupo3 << " usuarios ("
                 << porcentaje3 << "%)" << endl;
        }
        else
        {
            cout << "Todavia no hay usuarios activos.\n";
        }


        // LISTA DE USUARIOS

        cout << "\n========== USUARIOS REGISTRADOS ==========\n";

        cout << left << setw(10) << "ID"
             << setw(25) << "USUARIO"
             << "EDAD" << endl;

        cout << "-----------------------------------------------\n";

        ifstream lectura(ARCHIVO_USUARIOS, ios::binary);

        if (lectura.is_open())
        {
            while (lectura.read((char*)&usuario, sizeof(Usuario)))
            {
                if (usuario.eliminado == false)
                {
                    cout << left << setw(10) << usuario.idUsuario
                         << setw(25) << usuario.nombreUsuario
                         << usuario.edad << " anios" << endl;
                }
            }

            lectura.close();
        }

        cout << "\n===============================================\n";
    }
    else
    {
        cout << "\nNo se pudo abrir el archivo de usuarios.\n";
    }
}


// MOSTRAR INFORMACION COMPLETA DE UN USUARIO

void mostrarDatosUsuario(Usuario usuario)
{
    Perfil perfil;
    Preferencias preferencias;

    bool tienePerfil = false;
    bool tienePreferencias = false;

    cout << "\n========== INFORMACION DEL USUARIO ==========\n";

    cout << "ID: " << usuario.idUsuario << endl;
    cout << "Nombre: " << usuario.nombre << endl;
    cout << "Apellido: " << usuario.apellido << endl;
    cout << "Nombre de usuario: " << usuario.nombreUsuario << endl;
    cout << "Instagram: " << usuario.igusuario << endl;

    cout << "Fecha de nacimiento: "
         << usuario.diaNacimiento << "/"
         << usuario.mesNacimiento << "/"
         << usuario.anioNacimiento << endl;

    cout << "Edad: " << usuario.edad << " anios" << endl;


    // BUSCAR PERFIL

    ifstream archivoPerfil(ARCHIVO_PERFILES, ios::binary);

    if (archivoPerfil.is_open())
    {
        while (archivoPerfil.read((char*)&perfil, sizeof(Perfil)))
        {
            if (perfil.idUsuario == usuario.idUsuario &&
                perfil.eliminado == false)
            {
                tienePerfil = true;
                break;
            }
        }

        archivoPerfil.close();
    }

    cout << "\n========== PERFIL ==========\n";

    if (tienePerfil == true)
    {
        cout << "Descripcion: " << perfil.descripcion << endl;

        cout << "Intereses: ";

        for (int i = 0; i < perfil.cantidadIntereses; i++)
        {
            int interes = perfil.intereses[i];

            if (interes >= 1 && interes <= 8)
            {
                cout << ListaInteresesReportes[interes - 1];

                if (i < perfil.cantidadIntereses - 1)
                {
                    cout << ", ";
                }
            }
        }

        cout << endl;
    }
    else
    {
        cout << "No tiene un perfil registrado.\n";
    }


    // BUSCAR PREFERENCIAS

    ifstream archivoPreferencias(ARCHIVO_PREFERENCIAS, ios::binary);

    if (archivoPreferencias.is_open())
    {
        while (archivoPreferencias.read(
            (char*)&preferencias, sizeof(Preferencias)))
        {
            if (preferencias.idUsuario == usuario.idUsuario &&
                preferencias.eliminado == false)
            {
                tienePreferencias = true;
            }
        }

        archivoPreferencias.close();
    }

    cout << "\n========== PREFERENCIAS ==========\n";

    if (tienePreferencias == true)
    {
        cout << "Edad minima: "
             << preferencias.edadMinima << endl;

        cout << "Edad maxima: "
             << preferencias.edadMaxima << endl;
    }
    else
    {
        cout << "No tiene preferencias registradas.\n";
    }

    cout << "\n============================================\n";
}


// BUSCAR USUARIO POR ID
void buscarUsuarioPorID()
{
    Usuario usuario;

    int idBuscado;
    bool encontrado = false;

    cout << "\n========== BUSCAR USUARIO POR ID ==========\n";

    cout << "Ingrese el ID del usuario: ";
    idBuscado = leerEntero(1, 999999);

    ifstream archivo(ARCHIVO_USUARIOS, ios::binary);

    if (archivo.is_open())
    {
        while (archivo.read((char*)&usuario, sizeof(Usuario)))
        {
            if (usuario.idUsuario == idBuscado &&
                usuario.eliminado == false)
            {
                encontrado = true;
                mostrarDatosUsuario(usuario);
            }
        }

        archivo.close();

        if (encontrado == false)
        {
            cout << "\nNo se encontro un usuario activo con ese ID.\n";
        }
    }
    else
    {
        cout << "\nNo se pudo abrir el archivo de usuarios.\n";
    }
}


void mostrarHistorial()
{
    string linea;

    ifstream archivo(ARCHIVO_HISTORIAL);

    if (archivo.is_open())
    {
        cout << "\n========== HISTORIAL DE ACTIVIDAD ==========\n";

        bool hayRegistros = false;

        while (getline(archivo, linea))
        {
            cout << linea << endl;
            hayRegistros = true;
        }

        if (hayRegistros == false)
        {
            cout << "\nEl historial esta vacio.\n";
        }

        archivo.close();
    }
    else
    {
        cout << "\nTodavia no existe un historial de actividad.\n";
    }

    cout << "\n============================================\n";
}


// MENU DE REPORTES

void menuReportes()
{
    if (autenticarAdministrador() == true)
    {
        int opcion;

        do
        {
            cout << "\n====================================\n";
            cout << "       REPORTES - ADMINISTRADOR\n";
            cout << "====================================\n";

            cout << "1. Estadisticas generales de usuarios\n";
            cout << "2. Buscar usuario por ID\n";
            cout << "3. Mostrar historial de actividad\n";
            cout << "4. Volver al menu principal\n";

            cout << "------------------------------------\n";
            cout << "Seleccione una opcion: ";

            opcion = leerEntero(1, 4);

            switch (opcion)
            {
                case 1:
                {
                    mostrarEstadisticas();
                    break;
                }

                case 2:
                {
                    buscarUsuarioPorID();
                    break;
                }

                case 3:
                {
                    mostrarHistorial();
                    break;
                }
                case 4:
                {
                    cout << "\nVolviendo al menu principal...\n";
                    break;
                }

                default:
                {
                    cout << "\nOpcion no valida.\n";
                    break;
                }
            }

        } while (opcion != 4);
    }
}
