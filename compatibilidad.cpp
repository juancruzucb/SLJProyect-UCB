#include <iostream>
#include <fstream>
#include <ctime>
#include "compatibilidad.h"
#include "constantes.h"
#include "PERFILES.h"
#include "PREFERENCIAS.h"
#include "CUESTIONARIO.h"
using namespace std;
int calcularPorcentaje(const int a[], const int b[])
{
    int coincidencias = 0;
    for (int i = 0; i < TOTAL_PREGUNTAS; i++)
    {
        if (a[i] == b[i])
        {
            coincidencias++;
        }
    }
    int porcentaje = (coincidencias * 100) / TOTAL_PREGUNTAS;
    return porcentaje;
}
int calcularEdad(Usuario usuario)
{
    time_t tiempo = time(0);
    tm* fecha = localtime(&tiempo);
    int anioActual = fecha->tm_year + 1900;
    int mesActual = fecha->tm_mon + 1;
    int diaActual = fecha->tm_mday;
    int edad = anioActual - usuario.anioNacimiento;
    if (mesActual < usuario.mesNacimiento ||
        (mesActual == usuario.mesNacimiento && diaActual < usuario.diaNacimiento))
    {
        edad--;
    }
    return edad;
}
bool cumpleFiltroEdad(int edadA, Preferencias prefA, int edadB, Preferencias prefB)
{
    bool cumpleA = false;
    bool cumpleB = false;
    if (edadB >= prefA.edadMinima &&
        edadB <= prefA.edadMaxima)
    {
        cumpleA = true;
    }
    if (edadA >= prefB.edadMinima &&
        edadA <= prefB.edadMaxima)
    {
        cumpleB = true;
    }
    if (cumpleA == true && cumpleB == true)
    {
        return true;
    }
    else
    {
        return false;
    }
}
int buscarCompatibles(int idUsuario, Resultado lista[], int &cantidadEvaluados)
{
    Usuario usuarioActual;
    Usuario aux;
    Preferencias prefActual;
    Cuestionario cuestActual;
    bool encontrado = false;
    int edadActual = 0;
    int cantidad = 0;
    cantidadEvaluados = 0;
    if (tienePerfil(idUsuario) == false)
    {
        cout << "Primero debes completar tu perfil." << endl;
        return 0;
    }
    if (tienePreferencias(idUsuario) == false)
    {
        cout << "Primero debes registrar tus preferencias." << endl;
        return 0;
    }
    if (tieneCuestionario(idUsuario) == false)
    {
        cout << "Primero debes completar tu cuestionario." << endl;
        return 0;
    }
    if (obtenerPreferencias(idUsuario, prefActual) == false)
    {
        cout << "No se pudieron obtener tus preferencias." << endl;
        return 0;
    }
    if (obtenerRespuestas(idUsuario, cuestActual) == false)
    {
        cout << "No se pudo obtener tu cuestionario." << endl;
        return 0;
    }
    ifstream archivo;
    archivo.open(ARCHIVO_USUARIOS, ios::binary);
    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Usuario)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false)
            {
                usuarioActual = aux;
                encontrado = true;
            }
        }
        if (encontrado == false)
        {
            archivo.close();
            cout << "No se encontro el usuario." << endl;
            return 0;
        }
        edadActual = calcularEdad(usuarioActual);
        archivo.clear();
        archivo.seekg(0, ios::beg);
        while (archivo.read((char*)&aux, sizeof(Usuario)))
        {
            if (aux.idUsuario != idUsuario && aux.eliminado == false)
            {
                if (tienePerfil(aux.idUsuario) == true && tienePreferencias(aux.idUsuario) == true && tieneCuestionario(aux.idUsuario) == true)
                {
                    Preferencias prefAux;
                    Cuestionario cuestAux;
                    if (obtenerPreferencias(aux.idUsuario, prefAux) == true)
                    {
                        if (obtenerRespuestas(aux.idUsuario, cuestAux) == true)
                        {
                            cantidadEvaluados++;
                            int edadAux = calcularEdad(aux);
                            if (cumpleFiltroEdad(edadActual, prefActual, edadAux, prefAux) == true)
                            {
                                if (cantidad < MAX_RESULTADOS)
                                {
                                    lista[cantidad].idUsuario = aux.idUsuario;
                                    lista[cantidad].porcentaje = calcularPorcentaje(cuestActual.respuestas, cuestAux.respuestas);
                                    lista[cantidad].eliminado = false;
                                    cantidad++;
                                }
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
        cout << "No se pudo abrir el archivo de usuarios." << endl;
        return 0;
    }
    return cantidad;
}

   
