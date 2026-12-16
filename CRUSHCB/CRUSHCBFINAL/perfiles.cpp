#include <iostream>
#include <fstream> 
#include <string>
#include <cstring>
#include "perfiles.h"
#include "constantes.h"
#include "utilidades.h"

using namespace std;


string ListaIntereses[8] ={
    "Musica",
    "Deportes",
    "Viajes",
    "Lectura",
    "Cine",
    "Tecnologia",
    "Arte",
    "Naturaleza"
};


bool tienePerfil(int idUsuario)
{
    Perfil aux;
    bool encontrado = false;

    ifstream archivo;
    archivo.open(ARCHIVO_PERFILES, ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Perfil)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false)
            {
                encontrado = true;
            }
        }

        archivo.close();
    }

    return encontrado;
}


// Pide la descripcion
void pedirDescripcion(Perfil &persona)
{
    cout << "Ingrese una descripcion (maximo 120 caracteres): ";
    leerTexto(persona.descripcion, 121);
}


// Pide hasta 3 intereses sin repetir
void pedirIntereses(Perfil &persona)
{
    persona.cantidadIntereses = 0;

    for (int i = 0; i < 3; i++)
    {
        persona.intereses[i] = 0;
    }

    int opcion = 0;

    cout << "\nPuede seleccionar hasta 3 intereses." << endl;
    cout << "Ingrese 0 cuando termine." << endl;

    do
    {
        cout << "\nINTERESES" << endl;

        for (int i = 0; i < 8; i++)
        {
            cout << i + 1 << ". " << ListaIntereses[i] << endl;
        }

        cout << "Seleccione un interes (0 para terminar): ";
        opcion = leerEntero(0, 8);

        if (opcion >= 1)
        {
            bool repetido = false;

            for (int i = 0; i < persona.cantidadIntereses; i++)
            {
                if (persona.intereses[i] == opcion)
                {
                    repetido = true;
                }
            }

            if (repetido == false && persona.cantidadIntereses < 3)
            {
                persona.intereses[persona.cantidadIntereses] = opcion; // cantidad de intereses indica en que posicion se va a guardar
                persona.cantidadIntereses++;
            }
            else
            {
                cout << "Interes repetido o limite alcanzado." << endl;
            }
        }

    } while (opcion != 0 && persona.cantidadIntereses < 3);
}


// Guarda un perfil nuevo al final del archivo
void guardarPerfil(Perfil &persona)
{
    ofstream archivo;

    archivo.open(ARCHIVO_PERFILES, ios::binary | ios::app);

    if (archivo.good()) 
    {
        archivo.write((char*)&persona, sizeof(Perfil)); 

        if (archivo.good()) 
        {
            cout << "Perfil registrado correctamente " << endl;
        }
        else
        {
            cout << "Error al guardar el perfil." << endl;
        }

        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir el archivo" << endl;
    }
}


void registrarPerfil(int idUsuario)
{
    Perfil persona;

    if (tienePerfil(idUsuario))
    {
        cout << "Ya tienes un perfil registrado." << endl;
    }
    else
    {
        persona.idUsuario = idUsuario;
        persona.eliminado = false;

        cout << "\nREGISTRO DE PERFIL" << endl;

        pedirDescripcion(persona);
        pedirIntereses(persona);

        guardarPerfil(persona);
    }
}


void verPerfil(int idUsuario)
{
    Perfil aux;
    bool encontrado = false;

    ifstream archivo;
    archivo.open(ARCHIVO_PERFILES, ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Perfil)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false) 
            {
                encontrado = true;

                cout << endl;
                cout << "==== MI PERFIL ====  " << endl;
                cout << "Descripcion: " << aux.descripcion << endl;
                cout << "Intereses:" << endl;

                for (int i = 0; i < aux.cantidadIntereses; i++)
                {
                    cout << ListaIntereses[aux.intereses[i] - 1] << endl; 
                }
            }
        }

        archivo.close();
    }

    if (encontrado == false)
    {
        cout << "No tienes un perfil registrado." << endl;
    }
}


void modificarPerfil(int idUsuario)
{
    Perfil aux;
    bool encontrado = false;
    streampos posicion;

    fstream archivo;
    archivo.open(ARCHIVO_PERFILES, ios::in | ios::out | ios::binary);

    if (archivo.good())
    {
        while (archivo.good() && encontrado == false)
        {
            posicion = archivo.tellg();

            if (archivo.read((char*)&aux, sizeof(Perfil)))
            {
                if (aux.idUsuario == idUsuario && aux.eliminado == false)
                {
                    encontrado = true;

                    cout << "\nMODIFICAR PERFIL" << endl;

                    pedirDescripcion(aux);
                    pedirIntereses(aux);

                    archivo.clear();
                    archivo.seekp(posicion);
                    archivo.write((char*)&aux, sizeof(Perfil));
                }
            }
        }

        archivo.close();
    }

    if (encontrado == false)
    {
        cout << "No se encontro un perfil para modificar." << endl;
    }
    else
    {
        cout << "Perfil modificado correctamente." << endl;
    }
}


void menuPerfil(int idUsuario)
{
    int opcion;

    do
    {
        cout << "\n====================================\n";
        cout << "             MI PERFIL\n";
        cout << "====================================\n";
        cout << "1. Registrar perfil\n";
        cout << "2. Ver mi perfil\n";
        cout << "3. Modificar perfil\n";
        cout << "4. Volver\n";
        cout << "------------------------------------\n";
        cout << "Seleccione una opcion: ";

        opcion = leerEntero(1, 4);

        switch (opcion)
        {
            case 1:
            {
                registrarPerfil(idUsuario);
                break;
            }

            case 2:
            {
                verPerfil(idUsuario);
                break;
            }

            case 3:
            {
                modificarPerfil(idUsuario);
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
