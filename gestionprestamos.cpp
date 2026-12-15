
#include "gestionprestamos.h"

// Constructor
GestionPrestamos::GestionPrestamos()
{
    cantidad = 0;
}

// Registrar un prestamo
bool GestionPrestamos::registrarPrestamo(int codLibro, int codUsuario)
{
    if (cantidad >= MAX_PRESTAMOS)
    {
        return false;
    }

    if (buscarPrestamo(codLibro) != -1)
    {
        return false;
    }

    // Verificar si el usuario ya tiene 2 prestamos activos (limite)
    int prestamosUsuario = 0;
    for (int i = 0; i < cantidad; i++)
    {
        if (prestamos[i].getCodigoUsuario() == codUsuario &&
            prestamos[i].getActivo())
        {
            prestamosUsuario++;
        }
    
    }

    if (prestamosUsuario >= 2)
    {
        return false;
    }

    prestamos[cantidad].setDatos(codLibro, codUsuario);
    cantidad++;

    return true;
}

// Buscar un prestamo por codigo de libro
int GestionPrestamos::buscarPrestamo(int codLibro)
{
    for (int i = 0; i < cantidad; i++)
    {
        if (prestamos[i].getCodigoLibro() == codLibro &&
            prestamos[i].getActivo())
        {
            return i;
        }
    }

    return -1;
}

// Devolver un libro
bool GestionPrestamos::devolverLibro(int codLibro)
{
    int posicion = buscarPrestamo(codLibro);

    if (posicion == -1)
    {
        return false;
    }

    prestamos[posicion].setActivo(false);

    return true;
}

// Consultar cantidad de prestamos
int GestionPrestamos::getCantidad()
{
    return cantidad;
}

// Obtener un prestamo por posicion
Prestamo GestionPrestamos::getPrestamo(int posicion)
{
    return prestamos[posicion];
}
