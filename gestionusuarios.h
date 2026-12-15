
#ifndef GESTIONUSUARIOS_H
#define GESTIONUSUARIOS_H

#include "usuario.h"

class GestionUsuarios
{
private:
    static const int MAX_USUARIOS = 100;
    Usuario usuarios[MAX_USUARIOS];
    int cantidad;

public:
    GestionUsuarios();

    bool registrarUsuario(Usuario nuevoUsuario);
    int buscarUsuario(int codigo);
    bool eliminarUsuario(int codigo);

    int getCantidad();
    Usuario getUsuario(int posicion);
};

#endif
