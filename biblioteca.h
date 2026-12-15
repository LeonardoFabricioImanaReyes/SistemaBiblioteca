
#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include "libro.h"

class Biblioteca
{
private:
    static const int MAX_LIBROS = 100;
    Libro libros[MAX_LIBROS];
    int cantidad;
    int buscarLibroRecursivoAux(int codigo, int posicion);

public:
    Biblioteca();

    bool registrarLibro(Libro nuevoLibro);
    int buscarLibro(int codigo);
    int buscarLibroRecursivo(int codigo);
    bool eliminarLibro(int codigo);
    bool cambiarDisponibilidad(int codigo, bool estado);
    void ordenarLibrosPorAnio();
    
    int getCantidad();
    Libro getLibro(int posicion);
};

#endif
