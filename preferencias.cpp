
#include <iostream>
#include <fstream>
#include "preferencias.h"

using namespace std;


bool tienePreferencias(int idUsuario)
{
    Preferencias aux;
    bool encontrado = false;

    ifstream archivo("Preferencias.bin", ios::binary);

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

        cin >> opcion;
        cin.ignore();

        switch (opcion)
        {
            case 1:
            {
                registrarPreferencias(idUsuario);
                break;
            }

            case 2:
            {
                verPreferencias(idUsuario);
                break;
            }

            case 3:
            {
                modificarPreferencias(idUsuario);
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
        cin >> persona.edadMinima;

        cout << "Edad maxima: ";
        cin >> persona.edadMaxima;

        if (persona.edadMinima <= 0 ||
            persona.edadMaxima < persona.edadMinima)
        {
            cout << "\nEl rango de edades no es valido." << endl;
        }
        else
        {
            cout << "\nQue genero prefieres?" << endl;
            cout << "1. Varones" << endl;
            cout << "2. Mujeres" << endl;
            cout << "3. Ambos" << endl;
            cout << "Seleccione una opcion: ";

            cin >> persona.generopreferido;

            if (persona.generopreferido < 1 ||
                persona.generopreferido > 3)
            {
                cout << "\nOpcion no valida." << endl;
            }
            else
            {
                ofstream archivo("Preferencias.bin",
                                 ios::binary | ios::app);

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
}


void verPreferencias(int idUsuario)
{
    Preferencias aux;
    bool encontrado = false;

    ifstream archivo("Preferencias.bin", ios::binary);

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

                cout << "Genero que prefiere: ";

                if (aux.generopreferido == 1)
                {
                    cout << "Varones" << endl;
                }
                else if (aux.generopreferido == 2)
                {
                    cout << "Mujeres" << endl;
                }
                else if (aux.generopreferido == 3)
                {
                    cout << "Ambos" << endl;
                }
            }
        }

        archivo.close();
    }

    if (encontrado == false)
    {
        cout << "\nNo tienes preferencias registradas." << endl;
    }
}


void modificarPreferencias(int idUsuario)
{
    Preferencias aux;
    bool encontrado = false;
    streampos posicion;

    fstream archivo("Preferencias.bin",
                    ios::in | ios::out | ios::binary);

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
                    cin >> aux.edadMinima;

                    cout << "Nueva edad maxima: ";
                    cin >> aux.edadMaxima;

                    if (aux.edadMinima <= 0 ||
                        aux.edadMaxima < aux.edadMinima)
                    {
                        cout << "\nEl rango de edades no es valido." << endl;
                    }
                    else
                    {
                        cout << "\nQue genero prefieres?" << endl;
                        cout << "1. Varones" << endl;
                        cout << "2. Mujeres" << endl;
                        cout << "3. Ambos" << endl;
                        cout << "Seleccione una opcion: ";

                        cin >> aux.generopreferido;

                        if (aux.generopreferido < 1 ||
                            aux.generopreferido > 3)
                        {
                            cout << "\nOpcion no valida." << endl;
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
