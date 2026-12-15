
#include "biblioteca.h"

using namespace std;

// Constructor
Biblioteca::Biblioteca()
{
    cantidad = 0;
}

// Registrar un libro
bool Biblioteca::registrarLibro(Libro nuevoLibro)
{
    if (cantidad >= MAX_LIBROS)
    {
        return false;
    }

    if (buscarLibro(nuevoLibro.getCodigo()) != -1)
    {
        return false;
    }

    libros[cantidad] = nuevoLibro;
    cantidad++;

    return true;
}

// Buscar un libro por codigo
int Biblioteca::buscarLibro(int codigo)
{
    for (int i = 0; i < cantidad; i++)
    {
        if (libros[i].getCodigo() == codigo)
        {
            return i;
        }
    }

    return -1;
}

// Eliminar un libro
bool Biblioteca::eliminarLibro(int codigo)
{
    int posicion = buscarLibro(codigo);

    if (posicion == -1)
    {
        return false;
    }

    for (int i = posicion; i < cantidad - 1; i++)
    {
        libros[i] = libros[i + 1];
    }

    cantidad--;

    return true;
}

// Cambiar disponibilidad de un libro
bool Biblioteca::cambiarDisponibilidad(int codigo, bool estado)
{
    int posicion = buscarLibro(codigo);

    if (posicion == -1)
    {
        return false;
    }

    libros[posicion].setDisponible(estado);

    return true;
}

// Consultar cantidad de libros
int Biblioteca::getCantidad()
{
    return cantidad;
}

// Obtener un libro por posicion
Libro Biblioteca::getLibro(int posicion)
{
    return libros[posicion];
}

void Biblioteca::ordenarLibrosPorAnio()
{
    for (int i = 0; i < cantidad - 1; i++)
    {
        for (int j = 0; j < cantidad - 1 - i; j++)
        {
            if (libros[j].getAnio() > libros[j + 1].getAnio())
            {
                Libro temporal = libros[j];

                libros[j] = libros[j + 1];

                libros[j + 1] = temporal;
            }
        }
    }
}

int Biblioteca::buscarLibroRecursivo(int codigo)
{
    return buscarLibroRecursivoAux(codigo, 0);
}

int Biblioteca::buscarLibroRecursivoAux(int codigo, int posicion)
{
    if (posicion >= cantidad)
    {
        return -1;
    }

    if (libros[posicion].getCodigo() == codigo)
    {
        return posicion;
    }

    return buscarLibroRecursivoAux(codigo, posicion + 1);
}