#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

#include "reportes.h"
#include "constantes.h"

using namespace std;

// Funcion recursiva para sumar porcentajes
int sumarPorcentajesRecursivo(
    const Resultado lista[],
    int cantidad,
    int posicion)
{
    if (posicion >= cantidad)
    {
        return 0;
    }
    else
    {
        if (lista[posicion].eliminado == false)
        {
            return lista[posicion].porcentaje +
                   sumarPorcentajesRecursivo(
                       lista, cantidad, posicion + 1
                   );
        }
        else
        {
            return sumarPorcentajesRecursivo(
                lista, cantidad, posicion + 1
            );
        }
    }
}

// Funcion para mostrar estadisticas
void mostrarEstadisticas(
    const Resultado lista[],
    int cantidad,
    int cantidadEvaluados)
{
    int cantidadCompatibles = 0;
    int mayor = 0;
    int menor = 0;
    bool primero = true;

    for (int i = 0; i < cantidad; i++)
    {
        if (lista[i].eliminado == false)
        {
            cantidadCompatibles++;

            if (primero == true)
            {
                mayor = lista[i].porcentaje;
                menor = lista[i].porcentaje;
                primero = false;
            }
            else
            {
                if (lista[i].porcentaje > mayor)
                {
                    mayor = lista[i].porcentaje;
                }

                if (lista[i].porcentaje < menor)
                {
                    menor = lista[i].porcentaje;
                }
            }
        }
    }

    cout << "\n===== REPORTES ESTADISTICOS =====" << endl;

    cout << "Perfiles evaluados: "
         << cantidadEvaluados << endl;

    cout << "Perfiles que cumplen el filtro de edad: "
         << cantidadCompatibles << endl;

    if (cantidadCompatibles > 0)
    {
        int suma = sumarPorcentajesRecursivo(
            lista, cantidad, 0
        );

        float promedio = (float)suma / cantidadCompatibles;

        cout << fixed << setprecision(2);

        cout << "Promedio de compatibilidad: "
             << promedio << "%" << endl;

        cout << "Mayor compatibilidad: "
             << mayor << "%" << endl;

        cout << "Menor compatibilidad: "
             << menor << "%" << endl;
    }
    else
    {
        cout << "No hay datos suficientes para calcular el promedio."
             << endl;
    }
}

// Funcion auxiliar para mostrar los datos
void mostrarDatosUsuarioReporte(Usuario usuario)
{
    cout << "\nID: " << usuario.idUsuario << endl;

    cout << "Nombre: "
         << usuario.nombre << " "
         << usuario.apellido << endl;

    cout << "Instagram: "
         << usuario.igusuario << endl;

    cout << "-----------------------------" << endl;
}

// Funcion para buscar usuario por ID
void buscarUsuarioPorID(int idBuscado)
{
    Usuario aux;
    bool encontrado = false;

    ifstream archivo;
    archivo.open(ARCHIVO_USUARIOS, ios::binary);

    if (archivo.good())
    {
        while (encontrado == false &&
               archivo.read((char*)&aux, sizeof(Usuario)))
        {
            if (aux.idUsuario == idBuscado &&
                aux.eliminado == false)
            {
                mostrarDatosUsuarioReporte(aux);
                encontrado = true;
            }
        }

        archivo.close();

        if (encontrado == false)
        {
            cout << "Usuario no encontrado." << endl;
        }
    }
    else
    {
        cout << "No se pudo abrir el archivo de usuarios." << endl;
    }
}

// Funcion para buscar usuario por nombre
void buscarUsuarioPorNombre(string nombreBuscado)
{
    Usuario aux;
    bool encontrado = false;

    ifstream archivo;
    archivo.open(ARCHIVO_USUARIOS, ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Usuario)))
        {
            string nombreCompleto =
                string(aux.nombre) + " " + aux.apellido;

            if (aux.eliminado == false &&
                (nombreBuscado == aux.nombre ||
                 nombreBuscado == aux.apellido ||
                 nombreBuscado == nombreCompleto))
            {
                mostrarDatosUsuarioReporte(aux);
                encontrado = true;
            }
        }

        archivo.close();

        if (encontrado == false)
        {
            cout << "Usuario no encontrado." << endl;
        }
    }
    else
    {
        cout << "No se pudo abrir el archivo de usuarios." << endl;
    }
}

// Funcion para consultar el historial
void mostrarHistorial()
{
    string linea;
    bool hayDatos = false;

    ifstream archivo;
    archivo.open(ARCHIVO_HISTORIAL);

    if (archivo.good())
    {
        cout << "\n===== HISTORIAL DE ACTIVIDAD =====" << endl;

        while (getline(archivo, linea))
        {
            cout << linea << endl;
            hayDatos = true;
        }

        if (hayDatos == false)
        {
            cout << "El historial esta vacio." << endl;
        }

        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir el archivo de historial." << endl;
    }
}