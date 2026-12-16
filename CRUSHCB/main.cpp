#include <iostream>

#include "usuarios.h"
#include "constantes.h"
#include "utilidades.h"
#include "perfiles.h"
#include "preferencias.h"
#include "cuestionario.h"
#include "compatibilidad.h"
#include "ranking.h"
#include "reportes.h"

using namespace std;


// FUNCIONES DE APOYO PARA LOS MENUS

void mostrarCompatibles(int idUsuario)
{
    Resultado lista[MAX_RESULTADOS];
    int cantidad = buscarCompatibles(idUsuario, lista);

    mostrarRanking(lista, cantidad);
}


void menuUsuario(int idUsuario);


void procesarRegistro()
{
    int idUsuario = registrarUsuario();

    if (idUsuario != -1)
    {
        cout << "\nRegistro exitoso.\n";
        cout << "Tu ID de usuario es: " << idUsuario << endl;

        menuUsuario(idUsuario);
    }
    else
    {
        cout << "\nNo se pudo completar el registro.\n";
    }
}


void procesarInicioSesion()
{
    int idUsuario = iniciarSesion();

    if (idUsuario != -1)
    {
        cout << "\nInicio de sesion exitoso.\n";
        cout << "Tu ID de usuario es: " << idUsuario << endl;

        menuUsuario(idUsuario);
    }
    else
    {
        cout << "\nNo se pudo iniciar sesion.\n";
    }
}


// MENU DEL USUARIO

void menuUsuario(int idUsuario)
{
    int opcion;

    do
    {
        cout << "\n====================================\n";
        cout << "          MENU PRINCIPAL\n";
        cout << "====================================\n";
        cout << "Bienvenido. Tu ID es: " << idUsuario << endl;
        cout << "------------------------------------\n";
        cout << "1. Mi cuenta\n";
        cout << "2. Mi perfil\n";
        cout << "3. Mis preferencias\n";
        cout << "4. Cuestionario\n";
        cout << "5. Buscar compatibles\n";
        cout << "6. Reportes (Solo Administrador)\n";
        cout << "7. Cerrar sesion\n";
        cout << "------------------------------------\n";
        cout << "Seleccione una opcion: ";

        opcion = leerEntero(1, 7);

        switch (opcion)
        {
            case 1:
            {
                // Si la cuenta fue eliminada se sale del menu
                if (menuMiCuenta(idUsuario) == true)
                {
                    opcion =7;
                }
                break;
            }

            case 2:
            {
                menuPerfil(idUsuario);
                break;
            }

            case 3:
            {
                menupreferencias(idUsuario);
                break;
            }

            case 4:
            {
                menuCuestionario(idUsuario);
                break;
            }

            case 5:
            {
                mostrarCompatibles(idUsuario);
                break;
            }

            case 6:
            {
                menuReportes();
                break;
            }

            case 7:
            {
                cout << "\nCerrando sesion...\n";
                break;
            }

            default:
            {
                cout << "\nOpcion no valida. Intente nuevamente.\n";
                break;
            }
        }

    } while (opcion != 7);
}


// MAIN PRINCIPAL

int main()
{
    int opcion;

    do
    {
        cout << "\n====================================\n";
        cout << "             CRUSH UCB\n";
        cout << "====================================\n";
        cout << "1. Registrarse\n";
        cout << "2. Iniciar sesion\n";
        cout << "3. Salir\n";
        cout << "------------------------------------\n";
        cout << "Seleccione una opcion: ";

        opcion = leerEntero(1, 3);

        switch (opcion)
        {
            case 1:
            {
                procesarRegistro();
                break;
            }

            case 2:
            {
                procesarInicioSesion();
                break;
            }

            case 3:
            {
                cout << "\nGracias por utilizar Crush UCB.\n";
                break;
            }

            default:
            {
                cout << "\nOpcion no valida. Intente nuevamente.\n";
                break;
            }
        }

    } while (opcion != 3);

    return 0;
}
