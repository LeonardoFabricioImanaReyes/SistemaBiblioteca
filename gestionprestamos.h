
#ifndef GESTIONPRESTAMOS_H
#define GESTIONPRESTAMOS_H

#include "prestamo.h"

class GestionPrestamos
{
private:
    static const int MAX_PRESTAMOS = 100;
    Prestamo prestamos[MAX_PRESTAMOS];
    int cantidad;

public:
    GestionPrestamos();

    bool registrarPrestamo(int codLibro, int codUsuario);
    int buscarPrestamo(int codLibro);
    bool devolverLibro(int codLibro);

    int getCantidad();
    Prestamo getPrestamo(int posicion);
};

#endif
