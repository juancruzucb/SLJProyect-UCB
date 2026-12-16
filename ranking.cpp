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

// Funcion para mostrar el perfil de una persona
void mostrarPerfilEnRanking(int idUsuario)
{
    Perfil perfil;
    bool encontrado = false;

    const char* listaIntereses[8] =
    {
        "Musica",
        "Deportes",
        "Viajes",
        "Lectura",
        "Cine",
        "Tecnologia",
        "Arte",
        "Naturaleza"
    };

    ifstream archivo;
    archivo.open(ARCHIVO_PERFILES, ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&perfil, sizeof(Perfil)))
        {
            if (perfil.idUsuario == idUsuario &&
                perfil.eliminado == false)
            {
                encontrado = true;

                cout << "\n===== PERFIL PERSONAL =====" << endl;

                cout << "Descripcion: "
                     << perfil.descripcion << endl;

                cout << "Intereses:" << endl;

                if (perfil.cantidadIntereses == 0)
                {
                    cout << "No registra intereses." << endl;
                }

                for (int i = 0; i < perfil.cantidadIntereses; i++)
                {
                    int posicion = perfil.intereses[i] - 1;

                    if (posicion >= 0 && posicion < 8)
                    {
                        cout << "- " << listaIntereses[posicion] << endl;
                    }
                }
            }
        }

        archivo.close();

        if (encontrado == false)
        {
            cout << "No se encontro el perfil." << endl;
        }
    }
    else
    {
        cout << "No se pudo abrir el archivo de perfiles." << endl;
    }
}

// Funcion para mostrar las preferencias
void mostrarPreferenciasEnRanking(int idUsuario)
{
    Preferencias preferencias;
    bool encontrado = false;

    ifstream archivo;
    archivo.open(ARCHIVO_PREFERENCIAS, ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&preferencias, sizeof(Preferencias)))
        {
            if (preferencias.idUsuario == idUsuario &&
                preferencias.eliminado == false)
            {
                encontrado = true;

                cout << "\n===== PREFERENCIAS =====" << endl;

                cout << "Edad minima: "
                     << preferencias.edadMinima << " anos" << endl;

                cout << "Edad maxima: "
                     << preferencias.edadMaxima << " anos" << endl;
            }
        }

        archivo.close();

        if (encontrado == false)
        {
            cout << "No se encontraron preferencias." << endl;
        }
    }
    else
    {
        cout << "No se pudo abrir el archivo de preferencias." << endl;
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
            while (cantidadUsuarios < MAX_USUARIOS &&
                   archivo.read((char*)&aux, sizeof(Usuario)))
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
                        cout << "\n==================================" << endl;

                        cout << "PUESTO: " << puesto << endl;

                        cout << "Nombre: "
                             << usuarios[j].nombre << " "
                             << usuarios[j].apellido << endl;

                        cout << "Usuario: "
                             << usuarios[j].nombreUsuario << endl;

                        cout << "Instagram: "
                             << usuarios[j].igusuario << endl;

                        cout << "Compatibilidad: "
                             << listaOrdenada[i].porcentaje << "%" << endl;

                        mostrarPerfilEnRanking(listaOrdenada[i].idUsuario);

                        mostrarPreferenciasEnRanking(listaOrdenada[i].idUsuario);

                        cout << "==================================" << endl;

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
        }
        else
        {
            cout << "No se pudo abrir el archivo de usuarios." << endl;
        }
    }
}
