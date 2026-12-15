
#include "usuario.h"

using namespace std;

// Constructor
Usuario::Usuario()
{
    codigo = 0;
    nombre = "";
    telefono = "";
}

// Asignar datos al usuario
void Usuario::setDatos(int cod, string nom, string tel)
{
    codigo = cod;
    nombre = nom;
    telefono = tel;
}

// Consultar atributos
int Usuario::getCodigo()
{
    return codigo;
}

string Usuario::getNombre()
{
    return nombre;
}

string Usuario::getTelefono()
{
    return telefono;
}
