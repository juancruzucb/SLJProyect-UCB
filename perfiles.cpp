#include <iostream>
#include <fstream> // para leer y escribir en el archivo
#include <string>
#include <cstring>
#include "perfiles.h" //Incluimos nuestro propio archivo de encabezado.

using namespace std;


string ListaIntereses[8] ={
    "Musica",
    "Deportes",
    "Viajes",
    "Lectura",
    "Cine",
    "Tecnologia",
    "Arte",
    "Naturaleza"
};


void menuPerfil(int idUsuario)
{
    int opcion;

    do
    {
        cout << "\n====================================\n";
        cout << "             MI PERFIL\n";
        cout << "====================================\n";
        cout << "1. Registrar perfil\n";
        cout << "2. Ver mi perfil\n";
        cout << "3. Volver\n";
        cout << "------------------------------------\n";
        cout << "Seleccione una opcion: ";

        cin >> opcion;
        cin.ignore();

        switch (opcion)
        {
            case 1:
            {
                registrarPerfil(idUsuario);
                break;
            }

            case 2:
            {
                verPerfil(idUsuario);
                break;
            }

            case 3:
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

    } while (opcion != 3);
}


bool tienePerfil(int idUsuario)
{
    Perfil aux;
    bool encontrado = false;

    ifstream archivo;
    archivo.open("Perfiles.bin", ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Perfil)))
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


void registrarPerfil(int idUsuario)
{
    Perfil persona;

    if (tienePerfil(idUsuario))
    {
        cout << "Ya tienes un perfil registrado." << endl;
    } else{

    persona.idUsuario = idUsuario;
    persona.eliminado = false;

    string descripcion;

     cout << "\nREGISTRO DE PERFIL" << endl;

   do
   {
    cout << "Ingrese una descripcion (maximo 120 caracteres): ";
    cin.getline(persona.descripcion, 121);

    if (cin.fail())
    {
        cin.clear();
        cin.ignore();

        cout << "La descripcion es demasiado larga." << endl;
    }

} while (cin.fail() || strlen(persona.descripcion) > 120);

    persona.cantidadIntereses = 0;
    int opcion = 0;

    cout << "\nPuede seleccionar hasta 3 intereses." << endl;
    cout << "Ingrese 0 cuando termine." << endl;

      do
      {
        cout << "\nINTERESES" << endl;

        for (int i = 0; i < 8; i++)
        {
            cout << i + 1 << ". " << ListaIntereses[i] << endl;
        }

         cout << "Seleccione un interes: ";
         cin >> opcion;
         cin.ignore();

          if (opcion >= 1 && opcion <= 8)
          {
            bool repetido = false;

            for (int i = 0; i < persona.cantidadIntereses; i++)
            {
                if (persona.intereses[i] == opcion)
                {
                    repetido = true;
                }
            }

            if (repetido == false && persona.cantidadIntereses < 3)
            {
                persona.intereses[persona.cantidadIntereses] = opcion; // cantidad de intereses indica en que posicion se va a guardar y al irse sumando va de 0, 1 y asi sucesivamente
                persona.cantidadIntereses++;
            }
            else
            {
                cout << "Interes repetido o limite alcanzado." << endl;
            }
         }
           else if (opcion != 0)
           {
            cout << "Opcion no valida." << endl;
           }
     } while (opcion != 0 && persona.cantidadIntereses < 3);

    }
    
    ofstream archivo;

    archivo.open("Perfiles.bin", ios::binary | ios::app);

    if (archivo.good()) // Este if comprueba que se puede abrir el archivo y trabajar con el
    {
        archivo.write((char*)&persona, sizeof(Perfil)); // guarda toda la estructura de persona en el archivo
       
        if (archivo.good()){ //Este segundo if comprueba si la escritura se realizo sin que el flujo de archivo haya registrado un error.
            cout << "Perfil registrado correctamente " << endl;

        }
        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir el archivo" << endl;
    }
}


bool verPerfil(int idUsuario)
{
    Perfil aux; //
    bool encontrado = false;

    ifstream archivo;
    archivo.open("Perfiles.bin", ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Perfil)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false) // si el id del archivo y aux coinciden y no esta eliminado
            {
                encontrado = true;

                cout<< endl;
                cout << "==== MI PERFIL ====  " << endl;
                cout << "Descripcion: " << aux.descripcion << endl;
                cout << "Intereses:" << endl;

                for (int i = 0; i < aux.cantidadIntereses; i++)
                {
                    cout << ListaIntereses[aux.intereses[i] - 1] << endl; // se resta 1 porque el usuario inrgesa usando 1 como primer digito sin considerar al 0
                }
            }
        }

        archivo.close();
    }

    if (encontrado == false)
    {
        cout << "No tienes un perfil registrado." << endl;
    }

    return encontrado;
}






bool modificarPerfil(int idUsuario)
{
    Perfil aux;
    bool encontrado = false;

    fstream archivo;
    archivo.open("Perfiles.bin", ios::in | ios::out | ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&aux, sizeof(Perfil)))
        {
            if (aux.idUsuario == idUsuario && aux.eliminado == false)
            {
                encontrado = true;

                cout << "Ingrese la nueva descripcion: ";
                cin.ignore();
                cin.getline(aux.descripcion, 121);

                aux.cantidadIntereses = 0;

                int opcion = 0;

                do
                {
                    cout << "\nINTERESES" << endl;

                    for (int i = 0; i < 8; i++)
                    {
                        cout << i + 1 << ". " << ListaIntereses[i] << endl;
                    }

                    cout << "Seleccione un interes (0 para terminar): ";
                    cin >> opcion;

                    if (opcion >= 1 && opcion <= 8)
                    {
                        bool repetido = false;

                        for (int i = 0; i < aux.cantidadIntereses; i++)
                        {
                            if (aux.intereses[i] == opcion)
                            {
                                repetido = true;
                            }
                        }

                        if (repetido == false && aux.cantidadIntereses < 3)
                        {
                            aux.intereses[aux.cantidadIntereses] = opcion;
                            aux.cantidadIntereses++;
                        }
                        else
                        {
                            cout << "Interes repetido o limite alcanzado." << endl;
                        }
                    }
                    else if (opcion != 0)
                    {
                        cout << "Opcion no valida." << endl;
                    }

                } while (opcion != 0 && aux.cantidadIntereses < 3);

                archivo.seekp(-static_cast<int>(sizeof(Perfil)), ios::cur);
                archivo.write((char*)&aux, sizeof(Perfil));
                break;
            }
        }

        archivo.close();
    }

    if (encontrado == false)
    {
        cout << "No se encontro un perfil para modificar." << endl;
    }
    else
    {
        cout << "Perfil modificado correctamente." << endl;
    }

    return encontrado;
}
