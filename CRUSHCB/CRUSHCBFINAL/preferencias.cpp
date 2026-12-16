
#include <iostream>
#include <fstream>
#include "preferencias.h"
#include "constantes.h"
#include "utilidades.h"

using namespace std;


bool tienePreferencias(int idUsuario)
{
    Preferencias aux;
    bool encontrado = false;

    ifstream archivo(ARCHIVO_PREFERENCIAS, ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Preferencias)))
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


void menupreferencias(int idUsuario)
{
    int opcion;

    do
    {
        cout << "\n====================================\n";
        cout << "          MIS PREFERENCIAS\n";
        cout << "====================================\n";
        cout << "1. Registrar preferencias\n";
        cout << "2. Mostrar preferencias\n";
        cout << "3. Modificar preferencias\n";
        cout << "4. Volver\n";
        cout << "------------------------------------\n";
        cout << "Seleccione una opcion: ";

        opcion = leerEntero(1, 4);

        if (opcion == 1)
        {
            registrarPreferencias(idUsuario);
        }
        else if (opcion == 2)
        {
            verPreferencias(idUsuario);
        }
        else if (opcion == 3)
        {
            modificarPreferencias(idUsuario);
        }
        else if (opcion == 4)
        {
            cout << "\nVolviendo al menu principal...\n";
        }
        else
        {
            cout << "\nOpcion no valida.\n";
        }

    } while (opcion != 4);
}


void registrarPreferencias(int idUsuario)
{
    Preferencias persona;

    if (tienePreferencias(idUsuario))
    {
        cout << "\nYa tienes preferencias registradas." << endl;
    }
    else
    {
        persona.idUsuario = idUsuario;
        persona.eliminado = false;

        cout << "\n===== REGISTRAR PREFERENCIAS =====" << endl;

        cout << "Edad minima: ";
        persona.edadMinima = leerEntero(1, 100);

        cout << "Edad maxima: ";
        persona.edadMaxima = leerEntero(1, 100);

        if (persona.edadMinima <= 0 ||
            persona.edadMaxima < persona.edadMinima)
        {
            cout << "\nEl rango de edades no es valido." << endl;
        }
        else
        {
            ofstream archivo(ARCHIVO_PREFERENCIAS, ios::binary | ios::app);

            if (archivo.good())
            {
                archivo.write((char*)&persona, sizeof(Preferencias));

                if (archivo.good())
                {
                    cout << "\nPreferencias registradas correctamente." << endl;
                }
                else
                {
                    cout << "\nError al guardar las preferencias." << endl;
                }

                archivo.close();
            }
            else
            {
                cout << "\nNo se pudo abrir el archivo." << endl;
            }
        }
    }
}


void verPreferencias(int idUsuario)
{
    Preferencias aux;
    bool encontrado = false;

    ifstream archivo(ARCHIVO_PREFERENCIAS, ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Preferencias)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false)
            {
                encontrado = true;

                cout << "\n===== MIS PREFERENCIAS =====" << endl;
                cout << "Edad minima: " << aux.edadMinima << endl;
                cout << "Edad maxima: " << aux.edadMaxima << endl;
            }
        }

        archivo.close();
    }

    if (encontrado == false)
    {
        cout << "\nNo tienes preferencias registradas." << endl;
    }
}


bool obtenerPreferencias(int idUsuario, Preferencias &p)
{
    Preferencias aux;
    bool encontrado = false;

    ifstream archivo(ARCHIVO_PREFERENCIAS, ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Preferencias)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false)
            {
                p = aux;
                encontrado = true;
            }
        }

        archivo.close();
    }

    return encontrado;
}


void modificarPreferencias(int idUsuario)
{
    Preferencias aux;
    bool encontrado = false;
    streampos posicion;

    fstream archivo(ARCHIVO_PREFERENCIAS, ios::in | ios::out | ios::binary);

    if (archivo.good())
    {
        while (archivo.good() && encontrado == false)
        {
            posicion = archivo.tellg();

            if (archivo.read((char*)&aux, sizeof(Preferencias)))
            {
                if (aux.idUsuario == idUsuario && aux.eliminado == false)
                {
                    encontrado = true;

                    cout << "\n===== MODIFICAR PREFERENCIAS =====" << endl;

                    cout << "Nueva edad minima: ";
                    aux.edadMinima = leerEntero(1, 100);

                    cout << "Nueva edad maxima: ";
                    aux.edadMaxima = leerEntero(1, 100);

                    if (aux.edadMinima <= 0 ||
                        aux.edadMaxima < aux.edadMinima)
                    {
                        cout << "\nEl rango de edades no es valido." << endl;
                    }
                    else
                    {
                        archivo.clear();
                        archivo.seekp(posicion);

                        archivo.write((char*)&aux, sizeof(Preferencias));

                        if (archivo.good())
                        {
                            cout << "\nPreferencias modificadas correctamente." << endl;
                        }
                        else
                        {
                            cout << "\nError al guardar los cambios." << endl;
                        }
                    }
                }
            }
        }

        archivo.close();
    }
    else
    {
        cout << "\nNo se pudo abrir el archivo." << endl;
    }

    if (encontrado == false)
    {
        cout << "\nNo tienes preferencias registradas." << endl;
    }
}
