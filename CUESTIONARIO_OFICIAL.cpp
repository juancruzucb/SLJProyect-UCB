#include <iostream>
#include <fstream>
#include <string>
#include "cuestionario.h"

using namespace std;

string preguntas[10] =
{
    "Que actividad prefieres?",
    "Que plan disfrutas mas?",
    "Que tipo de musica escuchas?",
    "Que prefieres hacer en tu tiempo libre?",
    "Que ambiente te gusta mas?",
    "Que actividad te interesa aprender?",
    "Que tipo de pelicula prefieres?",
    "Como prefieres viajar?",
    "Que valoras en una amistad?",
    "Que plan elegirias para un fin de semana?"
};

string alternativas[10][4] =
{
    {"Deporte", "Arte", "Tecnologia", "Lectura"},
    {"Salir", "Quedar en casa", "Viajar", "Hacer ejercicio"},
    {"Pop", "Rock", "Regueton", "Electronica"},
    {"Leer", "Jugar", "Crear", "Pasear"},
    {"Tranquilo", "Social", "Natural", "Urbano"},
    {"Cocina", "Programacion", "Musica", "Fotografia"},
    {"Comedia", "Accion", "Romance", "Ciencia ficcion"},
    {"Avion", "Auto", "Tren", "A pie"},
    {"Confianza", "Humor", "Lealtad", "Intereses comunes"},
    {"Fiesta", "Descanso", "Aventura", "Estudio"}
};



bool tieneCuestionario(int idUsuario)
{
    Cuestionario aux;
    bool encontrado = false;

    ifstream archivo;
    archivo.open("Cuestionarios.bin", ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Cuestionario)))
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



bool obtenerRespuestas(int idUsuario, Cuestionario &c)
{
    Cuestionario aux;
    bool encontrado = false;

    ifstream archivo;
    archivo.open("Cuestionarios.bin", ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Cuestionario)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false)
            {
                c = aux; // copiamos toda la estructura leida a la variable que recibimos por referencia.
                encontrado = true;
            }
        }

        archivo.close();
    }

    return encontrado;
}



void registrarCuestionario(int idUsuario)
{
    Cuestionario persona;

    if (tieneCuestionario(idUsuario))
    {
        cout << "Ya respondiste el cuestionario." << endl;
    }
    else
    {
        persona.idUsuario = idUsuario;
        persona.eliminado = false;

        cout << "===== CUESTIONARIO ======" << endl;

        for (int i = 0; i < 10; i++)
        {
            cout << "\n" << i + 1 << ". " << preguntas[i] << endl;

            for (int j = 0; j < 4; j++)
            {
                cout << j + 1 << ". " << alternativas[i][j] << endl;
            }

            cout << "Elige una opcion: ";
            cin >> persona.respuestas[i];

            while (persona.respuestas[i] < 1 || persona.respuestas[i] > 4)
            {
                cout << "Opcion no valida. Intenta nuevamente: ";
                cin >> persona.respuestas[i];
            }
        }

        ofstream archivo;
        archivo.open("Cuestionarios.bin", ios::binary | ios::app);

        if (archivo.good())
        {
            archivo.write((char*)&persona, sizeof(Cuestionario));

            if (archivo.good())
            {
                cout << "Cuestionario registrado correctamente." << endl;
            }
            else
            {
                cout << "Error al guardar el cuestionario." << endl;
            }

            archivo.close();
        }
        else
        {
            cout << "No se pudo abrir el archivo." << endl;
        }
    }
}


void consultarCuestionario(int idUsuario)
{
    Cuestionario persona;
    bool encontrado = false;

    ifstream archivo;
    archivo.open("Cuestionarios.bin", ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&persona, sizeof(Cuestionario)))
        {
            if (persona.idUsuario == idUsuario && persona.eliminado == false)
            {
                encontrado = true;

                cout << "TUS RESPUESTAS" << endl;

                for (int i = 0; i < 10; i++)
                {
                    cout << "\n" << preguntas[i] << endl;
                    cout << alternativas[i][persona.respuestas[i] - 1] << endl;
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
        cout << "No tienes un cuestionario registrado." << endl;
    }
}