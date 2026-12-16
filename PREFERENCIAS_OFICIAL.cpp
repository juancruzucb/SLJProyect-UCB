#include <iostream>
#include <fstream>
#include "preferencias.h"

using namespace std;


void registrarPreferencias(int idUsuario)
{
    Preferencias persona;
    bool registrado = false;

    if (tienePreferencias(idUsuario))
    {
        cout << "Ya tienes preferencias registradas." << endl;
    }
    else
    {
        persona.idUsuario = idUsuario;
        persona.eliminado = false;

        cout << "Edad minima: ";
        cin >> persona.edadMinima;

        cout << "Edad maxima: ";
        cin >> persona.edadMaxima;

        if (persona.edadMinima <= 0 || persona.edadMaxima < persona.edadMinima)
        {
            cout << "El rango de edades no es valido." << endl;
        }
        else
        {
            ofstream archivo;
            archivo.open("Preferencias.bin", ios::binary | ios::app);

            if (archivo.good())
            {
                archivo.write((char*)&persona, sizeof(Preferencias));

                if (archivo.good())
                {
                    registrado = true;
                    cout << "Preferencias registradas correctamente." << endl;
                }
                else
                {
                    cout << "Error al guardar las preferencias." << endl;
                }

                archivo.close();
            }
            else
            {
                cout << "No se pudo abrir el archivo." << endl;
            }
        }
    }
}

bool tienePreferencias(int idUsuario)
{
    Preferencias aux;
    bool encontrado = false;

    ifstream archivo;
    archivo.open("Preferencias.bin", ios::binary);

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


void modificarPreferencias(int idUsuario)
{
    Preferencias aux;
    bool encontrado = false;
    streampos posicion;

    fstream archivo;
    archivo.open("Preferencias.bin", ios::in | ios::out | ios::binary);

    if (archivo.good())
    {
        while (encontrado == false && archivo.good())
        {
            posicion = archivo.tellg();

            if (archivo.read((char*)&aux, sizeof(Preferencias)))
            {
                if (aux.idUsuario == idUsuario && aux.eliminado == false)
                {
                    encontrado = true;

                    cout << "Nueva edad minima: ";
                    cin >> aux.edadMinima;

                    cout << "Nueva edad maxima: ";
                    cin >> aux.edadMaxima;

                    if (aux.edadMinima > 0 && aux.edadMaxima >= aux.edadMinima)
                    {
                        archivo.seekp(posicion);
                        archivo.write((char*)&aux, sizeof(Preferencias));

                        if (archivo.good())
                        {
                            cout << "Preferencias modificadas correctamente." << endl;
                        }
                        else
                        {
                            cout << "Error al guardar los cambios." << endl;
                        }
                    }
                    else
                    {
                        cout << "El rango de edades no es valido." << endl;
                    }
                }
            }
        }

        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir el archivo." << endl;
    }

    if (encontrado == false)
    {
        cout << "No se encontraron preferencias." << endl;
    }
}