
#include "prestamo.h"

// Constructor
Prestamo::Prestamo()
{
    codigoLibro = 0;
    codigoUsuario = 0;
    activo = false;
}

// Asignar datos al prestamo
void Prestamo::setDatos(int codLibro, int codUsuario)
{
    codigoLibro = codLibro;
    codigoUsuario = codUsuario;
    activo = true;
}

// Consultar atributos
int Prestamo::getCodigoLibro()
{
    return codigoLibro;
}

int Prestamo::getCodigoUsuario()
{
    return codigoUsuario;
}

bool Prestamo::getActivo()
{
    return activo;
}

// Cambiar estado del prestamo
void Prestamo::setActivo(bool estado)
{
    activo = estado;
}
