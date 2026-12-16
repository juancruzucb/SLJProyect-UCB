
#include <iostream>
#include <fstream>
#include <cstring>
#include <ctime>

#include "utilidades.h"
#include "constantes.h"

using namespace std;

int leerEntero(int minimo, int maximo) {

    int numero;
    while (true) {

        cin >> numero;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Ingrese un numero valido: ";
        }



        else if (numero < minimo || numero > maximo) {
            cout << "Ingrese un numero entre "
                 << minimo << " y " << maximo << ": ";
        }
        else {

            cin.ignore(1000, '\n');
            return numero;
        }
    }
}


void leerTexto(char texto[], int tamaño) {
    cin.getline(texto, tamaño);

    while (cin.fail()) {
        cin.clear();
        cin.ignore();
        cout << "Texto demasiado largo. Intente nuevamente: ";
        cin.getline(texto, tamaño);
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
