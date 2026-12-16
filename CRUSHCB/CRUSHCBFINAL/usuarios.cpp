
#include <iostream>
#include <fstream>
#include <cstring>
#include <ctime>

#include "usuarios.h"
#include "constantes.h"
#include "utilidades.h"

using namespace std;


// VALIDAR FECHA DE NACIMIENTO

bool validarFecha(int dia, int mes, int anio)
{
    time_t ahora = time(0);
    tm *fechaActual = localtime(&ahora);

    int anioActual = fechaActual->tm_year + 1900;
    int mesActual = fechaActual->tm_mon + 1;
    int diaActual = fechaActual->tm_mday;

    if (anio < 1900 || anio > anioActual)
    {
        return false;
    }

    if (mes < 1 || mes > 12)
    {
        return false;
    }

    if (dia < 1)
    {
        return false;
    }

    int diasMes[] = {31, 28, 31, 30, 31, 30,
                     31, 31, 30, 31, 30, 31};

    bool bisiesto = (anio % 400 == 0) ||
                    (anio % 4 == 0 && anio % 100 != 0);

    if (mes == 2 && bisiesto)
    {
        diasMes[1] = 29;
    }

    if (dia > diasMes[mes - 1])
    {
        return false;
    }

    // Comprobar que no sea una fecha futura

    if (anio == anioActual)
    {
        if (mes > mesActual)
        {
            return false;
        }

        if (mes == mesActual && dia > diaActual)
        {
            return false;
        }
    }

    return true;
}


// CALCULAR EDAD AUTOMATICAMENTE

int CalcularEdad(int dia, int mes, int anio)
{
    time_t ahora = time(0);
    tm *fechaActual = localtime(&ahora);

    int edad = fechaActual->tm_year + 1900 - anio;

    int mesActual = fechaActual->tm_mon + 1;
    int diaActual = fechaActual->tm_mday;

    if (mesActual < mes || (mesActual == mes && diaActual < dia))
    {
        edad--;
    }

    return edad;
}


// REGISTRAR USUARIO

int registrarUsuario()
{
    Usuario usuario;
    Usuario aux;

    int mayorID = 0;
    bool nombreRepetido = false;

    cout << "\n========== REGISTRO ==========\n";

    cout << "Ingrese su nombre: ";
    leerTexto(usuario.nombre, sizeof(usuario.nombre));

    cout << "Ingrese su apellido: ";
    leerTexto(usuario.apellido, sizeof(usuario.apellido));

    cout << "Cree un nombre de usuario: ";
    leerTexto(usuario.nombreUsuario, sizeof(usuario.nombreUsuario));

    cout << "Cree una contrasena: ";
    leerTexto(usuario.contrasena, sizeof(usuario.contrasena));

    cout << "Ingrese su Instagram: ";
    leerTexto(usuario.igusuario, sizeof(usuario.igusuario));


    // SOLICITAR FECHA DE NACIMIENTO

    cout << "\nIngrese su fecha de nacimiento:\n";

    do
    {
        cout << "Dia: ";
        usuario.diaNacimiento = leerEntero(1, 31);

        cout << "Mes: ";
        usuario.mesNacimiento = leerEntero(1, 12);

        time_t ahora = time(0);
        tm *fechaActual = localtime(&ahora);

        int anioActual = fechaActual->tm_year + 1900;

        cout << "Anio: ";
        usuario.anioNacimiento = leerEntero(1900, anioActual);

        if (validarFecha(usuario.diaNacimiento,
                         usuario.mesNacimiento,
                         usuario.anioNacimiento) == false)
        {
            cout << "\nFecha de nacimiento no valida.\n";
            cout << "Ingrese nuevamente su fecha.\n\n";
        }

    } while (validarFecha(usuario.diaNacimiento,
                          usuario.mesNacimiento,
                          usuario.anioNacimiento) == false);


    // CALCULAR Y VALIDAR EDAD

    int edad = CalcularEdad(usuario.diaNacimiento,
                            usuario.mesNacimiento,
                            usuario.anioNacimiento);

    cout << "\nSu edad calculada es: " << edad << " anios.\n";

    if (edad < EDAD_MINIMA || edad > EDAD_MAXIMA)
    {
        cout << "\nNo cumple con el rango de edad permitido.\n";
        cout << "Edad permitida: " << EDAD_MINIMA
             << " a " << EDAD_MAXIMA << " anios.\n";

        return -1;
    }
    usuario.edad=edad;



    ifstream lectura(ARCHIVO_USUARIOS, ios::binary);

    if (lectura.is_open())
    {
        while (lectura.read((char*)&aux, sizeof(Usuario)))
        {
            // Buscar el ID mas alto

            if (aux.idUsuario > mayorID)
            {
                mayorID = aux.idUsuario;
            }



            if (strcmp(aux.nombreUsuario, usuario.nombreUsuario) == 0)
            {
                nombreRepetido = true;
            }
        }

        lectura.close();
    }

    if (nombreRepetido == true)
    {
        cout << "\nEse nombre de usuario ya existe.\n";
        cout << "Intente registrarse con otro.\n";

        return -1;
    }


    usuario.idUsuario = mayorID + 1;

    usuario.eliminado = false;



    ofstream archivo(ARCHIVO_USUARIOS, ios::binary | ios::app);

    if (!archivo.is_open())
    {
        cout << "\nError al abrir el archivo de usuarios.\n";
        return -1;
    }

    archivo.write((char*)&usuario, sizeof(Usuario));

    if (!archivo.good())
    {
        cout << "\nError al guardar los datos.\n";
        archivo.close();
        return -1;
    }

    archivo.close();

    registrarHistorial("Registro de nuevo usuario");

    cout << "\nRegistro completado correctamente.\n";
    cout << "Su ID de usuario es: " << usuario.idUsuario << endl;

    return usuario.idUsuario;
}


// INICIAR SESION

int iniciarSesion()
{
    Usuario usuario;

    char nombreUsuario[30];
    char contrasena[30];

    bool encontrado = false;
    int idEncontrado = -1;

    cout << "\n========== INICIAR SESION ==========\n";

    cout << "Nombre de usuario: ";
    leerTexto(nombreUsuario, sizeof(nombreUsuario));

    cout << "Contrasena: ";
    leerTexto(contrasena, sizeof(contrasena));

    ifstream archivo(ARCHIVO_USUARIOS, ios::binary);

    if (!archivo.is_open())
    {
        cout << "\nTodavia no existen usuarios registrados.\n";
        return -1;
    }

    while (archivo.read((char*)&usuario, sizeof(Usuario)))
    {
        if (strcmp(usuario.nombreUsuario, nombreUsuario) == 0
            && strcmp(usuario.contrasena, contrasena) == 0
            && usuario.eliminado == false)
        {
            encontrado = true;
            idEncontrado = usuario.idUsuario;
        }
    }

    archivo.close();

    if (encontrado == true)
    {
        registrarHistorial("Inicio de sesion de usuario");

        cout << "\nBienvenido, " << nombreUsuario << "!\n";

        return idEncontrado;
    }
    else
    {
        cout << "\nNombre de usuario o contrasena incorrectos.\n";

        return -1;
    }
}



bool eliminarCuenta(int idUsuario)
{
    fstream archivo(ARCHIVO_USUARIOS, ios::in | ios::out | ios::binary);

    if (!archivo)
    {
        cout << "\nNo se pudo abrir el archivo de usuarios.\n";
        return false;
    }

    Usuario usuario;
    char contrasenaIngresada[30];
    bool encontrado = false;
    bool eliminada = false;

    cout << "\nIngrese su contrasena actual: ";
    leerTexto(contrasenaIngresada, sizeof(contrasenaIngresada));

    while (archivo.read((char*)&usuario, sizeof(Usuario)) && !encontrado)
    {
        if (usuario.idUsuario == idUsuario && !usuario.eliminado)
        {
            encontrado = true;

            if (strcmp(usuario.contrasena, contrasenaIngresada) == 0)
            {
                streampos posicion = archivo.tellg();

                usuario.eliminado = true;

                archivo.clear();
                archivo.seekp(posicion - (streamoff)sizeof(Usuario));

                archivo.write((char*)&usuario, sizeof(Usuario));

                if (archivo.good())
                {
                    eliminada = true;
                    cout << "\nTu cuenta ha sido eliminada correctamente.\n";
                    cout << "Gracias por utilizar Crush UCB.\n";
                    registrarHistorial("Eliminacion logica de cuenta");
                }
                else
                {
                    cout << "\nNo se pudo guardar la eliminacion de la cuenta.\n";
                }
            }
            else
            {
                cout << "\nContrasena incorrecta.\n";
            }
        }
    }

    archivo.close();

    return eliminada;
}



// MOSTRAR LOS DATOS DE LA CUENTA

void mostrarMisDatos(int idUsuario)
{
    Usuario usuario;
    bool encontrado = false;

    ifstream lectura(ARCHIVO_USUARIOS, ios::binary);

    if (lectura.is_open())
    {
        while (lectura.read((char*)&usuario, sizeof(Usuario)))
        {
            if (usuario.idUsuario == idUsuario &&
                usuario.eliminado == false)
            {
                encontrado = true;

                cout << "\nNombre: " << usuario.nombre << endl;
                cout << "Apellido: " << usuario.apellido << endl;
                cout << "Usuario: " << usuario.nombreUsuario << endl;
                cout << "Instagram: " << usuario.igusuario << endl;

                cout << "Fecha de nacimiento: "
                     << usuario.diaNacimiento << "/"
                     << usuario.mesNacimiento << "/"
                     << usuario.anioNacimiento << endl;

                cout << "Edad: " << usuario.edad << " anios" << endl;

                cout << "ID: " << usuario.idUsuario << endl;
            }
        }

        lectura.close();
    }

    if (encontrado == false)
    {
        cout << "\nNo se encontro la cuenta.\n";
    }
}


// CAMBIAR CONTRASENA

void cambiarContrasena(int idUsuario)
{
    Usuario aux;
    bool encontrado = false;

    fstream archivo(ARCHIVO_USUARIOS,
                    ios::binary | ios::in | ios::out);

    if (archivo.is_open())
    {
        bool buscando = true;

        while (buscando && archivo.good())
        {
            streampos posicion = archivo.tellg();

            if (archivo.read((char*)&aux, sizeof(Usuario)))
            {
                if (aux.idUsuario == idUsuario &&
                    aux.eliminado == false)
                {
                    encontrado = true;
                    buscando = false;

                    cout << "\nIngrese la nueva contrasena: ";
                    leerTexto(aux.contrasena, sizeof(aux.contrasena));

                    archivo.clear();
                    archivo.seekp(posicion);
                    archivo.write((char*)&aux, sizeof(Usuario));

                    if (archivo.good())
                    {
                        cout << "\nContrasena actualizada correctamente.\n";
                        registrarHistorial("Cambio de contrasena");
                    }
                    else
                    {
                        cout << "\nNo se pudo guardar la nueva contrasena.\n";
                    }
                }
            }
            else
            {
                buscando = false;
            }
        }

        archivo.close();
    }
    else
    {
        cout << "\nNo se pudo abrir el archivo.\n";
    }

    if (encontrado == false)
    {
        cout << "\nNo se encontro la cuenta.\n";
    }
}




bool menuMiCuenta(int idUsuario)
{
    int opcion;
    bool cuentaEliminada = false;

    do
    {
        cout << "\n========== MI CUENTA ==========\n";
        cout << "1. Ver mis datos\n";
        cout << "2. Cambiar contrasena\n";
        cout << "3. Eliminar Cuenta\n";
        cout << "4. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";

        opcion = leerEntero(1, 4);

        switch (opcion)
        {
            case 1:
            {
                mostrarMisDatos(idUsuario);
                break;
            }

            case 2:
            {
                cambiarContrasena(idUsuario);
                break;
            }

            case 3:
            {
                if (eliminarCuenta(idUsuario) == true)
                {
                    cuentaEliminada = true;
                    opcion = 4;
                }
                break;
            }

            case 4:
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

    } while (opcion != 4);

    return cuentaEliminada;
}
