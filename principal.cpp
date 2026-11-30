
#include <iostream>
#include <string>
#include <fstream>
#include <cstring>

using namespace std;

struct Usuario
{
    char usuario[30];
    char contrasena[30];
};





void MenuOpciones(string NombreArchivo);
void RegistrarUsuario(string NombreArchivo);
void IniciarSesion(string NombreArchivo);

int main()
{
    string NombreArchivo = "Usuarios.bin";
    MenuOpciones(NombreArchivo);
    return 0;
}



void MenuOpciones(string NombreArchivo)
{
    int opcion = 0;
    do
    {
        system("cls");

        cout << "\tcrushCB" << endl;
        cout << "\t========" << endl;
        cout << "1. Registrarse" << endl;
        cout << "2. Iniciar sesion" << endl;
        cout << "0.Salir" << endl;

        cout << "Ingrese una opcion: "; cin >> opcion;
        switch (opcion)
        {
            case 1:
                RegistrarUsuario(  NombreArchivo);
                break;
            case 2:
                IniciarSesion(NombreArchivo);
                break;

            default:
                if (opcion != 0)
                {
                    cout << "NOVALIDO." << endl;
                    system("pause");
                }
                break;
        }
    } while (opcion != 0);



    cout << "Adios." << endl;
}



void RegistrarUsuario(string NombreArchivo)
{
    Usuario persona, aux;
    bool encontrado = false;

    cout << "\n\tREGISTRO" << endl;
    cout << "\t========" << endl;

    cout << "Ingrese un usuario: ";
    cin >> persona.usuario;

    cout << "Ingrese una contraseña: ";
    cin >> persona.contrasena;

    ifstream lectura;
    lectura.open(NombreArchivo, ios::binary);

    if (lectura.good())
    {
        while (lectura.read((char*)&aux, sizeof(Usuario)))
        {
            if (strcmp(aux.usuario, persona.usuario) == 0)
            {
                encontrado = true;
            }
        }

        lectura.close();
    }

    if (encontrado)
    {
        cout << "\nEl usuario ya existe." << endl;
        system("pause");
        return;
    }


    ofstream archivo;
    archivo.open(NombreArchivo, ios::binary | ios::app);

    if (archivo.good())
    {
        archivo.write((char*)&persona, sizeof(Usuario));

        archivo.close();

        cout << "\nRegistro exitoso." << endl;
        system("pause");
    }
    else
    {
        cout << "No es posible abrir el archivo." << endl;
        system("pause");
    }
}
void IniciarSesion(string NombreArchivo)
{
    Usuario persona;
    char usuario[30];
    char contrasena[30];
            bool encontrado = false;

    cout << "\n\tINICIAR SESION" << endl;

    cout << "Ingrese su usuario: ";
    cin >> usuario;

    cout << "Ingrese su contrasena: ";
    cin >> contrasena;
    ifstream archivo;
    archivo.open(NombreArchivo, ios::binary);

    if (archivo.good())
    {
        while (archivo.read((char*)&persona, sizeof(Usuario)))
        {
            if (strcmp(persona.usuario, usuario) == 0 &&
                strcmp(persona.contrasena, contrasena) == 0)
            {
                encontrado = true;
            }
        }
        archivo.close();

        if (encontrado)
        {
            cout << "\nInicio de sesion exitoso." << endl;
            cout << "Bienvenido/a " << usuario << endl;
        }
        else
        {
            cout << "\nUsuario o contrasena incorrectos." << endl;
        }

        system("pause");
    }
    else
    {
        cout << "\nNo existen usuarios registrados." << endl;
        system("pause");
    }
}
