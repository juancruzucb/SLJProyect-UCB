#include <iostream>
#include <fstream>
#include <cstring>
#include <ctime>
#include <limits>

#include "utilidades.h"
#include "constantes.h"

using namespace std;

int leerEntero(int minimo, int maximo) {

    int numero = minimo;
    bool valido = false;

    while (valido == false) {

        cin >> numero;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Ingrese un numero valido: ";
        }
        else if (numero < minimo || numero > maximo) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Ingrese un numero entre "
                 << minimo << " y " << maximo << ": ";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            valido = true;
        }
    }

    return numero;
}


void leerTexto(char texto[], int tamano) {
    cin.getline(texto, tamano);

    while (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Texto demasiado largo. Intente nuevamente: ";
        cin.getline(texto, tamano);
    }
}


void registrarHistorial(const char accion[]) {
    ofstream archivo(ARCHIVO_HISTORIAL, ios::app);
    if (archivo.is_open()) {
        time_t tiempo = time(0);
        tm* fecha = localtime(&tiempo);

        archivo << fecha->tm_mday << "/"
                << fecha->tm_mon + 1 << "/"
                << fecha->tm_year + 1900 << " ";
        archivo << fecha->tm_hour << ":"
                << fecha->tm_min << ":"
                << fecha->tm_sec << " - ";
        archivo << accion << endl;

        archivo.close();
    }
}
