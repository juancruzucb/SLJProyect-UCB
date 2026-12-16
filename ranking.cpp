#include <iostream>
#include <fstream>

#include "ranking.h"
#include "constantes.h"

using namespace std;

// Funcion para ordenar el ranking
void ordenarRanking(Resultado lista[], int cantidad)
{
    for (int i = 0; i < cantidad - 1; i++)
    {
        for (int j = 0; j < cantidad - i - 1; j++)
        {
            if (lista[j].porcentaje < lista[j + 1].porcentaje)
            {
                Resultado aux = lista[j];

                lista[j] = lista[j + 1];

                lista[j + 1] = aux;
            }
        }
    }
}

// Funcion para mostrar el ranking
void mostrarRanking(const Resultado lista[], int cantidad)
{
    Resultado listaOrdenada[MAX_RESULTADOS];
    int cantidadActivos = 0;

    for (int i = 0; i < cantidad && cantidadActivos < MAX_RESULTADOS; i++)
    {
        if (lista[i].eliminado == false)
        {
            listaOrdenada[cantidadActivos] = lista[i];
            cantidadActivos++;
        }
    }

    if (cantidadActivos == 0)
    {
        cout << "\nNo hay personas compatibles." << endl;
    }
    else
    {
        ordenarRanking(listaOrdenada, cantidadActivos);

        Usuario usuarios[MAX_USUARIOS];
        Usuario aux;
        int cantidadUsuarios = 0;

        ifstream archivo;
        archivo.open(ARCHIVO_USUARIOS, ios::binary);

        if (archivo.good())
        {
            while (archivo.read((char*)&aux, sizeof(Usuario)) &&
                   cantidadUsuarios < MAX_USUARIOS)
            {
                if (aux.eliminado == false)
                {
                    usuarios[cantidadUsuarios] = aux;
                    cantidadUsuarios++;
                }
            }

            archivo.close();

            cout << "\n===== RANKING DE COMPATIBILIDAD =====" << endl;

            int puesto = 1;

            for (int i = 0; i < cantidadActivos; i++)
            {
                bool encontrado = false;
                int j = 0;

                while (j < cantidadUsuarios && encontrado == false)
                {
                    if (usuarios[j].idUsuario == listaOrdenada[i].idUsuario)
                    {
                        cout << "\nPuesto: " << puesto << endl;

                        cout << "Nombre: "
                             << usuarios[j].nombre << " "
                             << usuarios[j].apellido << endl;

                        cout << "Compatibilidad: "
                             << listaOrdenada[i].porcentaje << "%" << endl;

                        cout << "Instagram: "
                             << usuarios[j].igusuario << endl;

                        cout << "--------------------------------" << endl;

                        encontrado = true;
                        puesto++;
                    }

                    j++;
                }

                if (encontrado == false)
                {
                    cout << "No se encontraron los datos del usuario ID: "
                         << listaOrdenada[i].idUsuario << endl;
                }
            }

            if (puesto == 1)
            {
                cout << "No se encontraron usuarios para mostrar." << endl;
            }
        }
        else
        {
            cout << "No se pudo abrir el archivo de usuarios." << endl;
        }
    }
}