
#include "gestionusuarios.h"



// Constructor
GestionUsuarios::GestionUsuarios()
{
    cantidad = 0;
}

// Registrar un usuario
bool GestionUsuarios::registrarUsuario(Usuario nuevoUsuario)
{
    if (cantidad >= MAX_USUARIOS)
    {
        return false;
    }

    if (buscarUsuario(nuevoUsuario.getCodigo()) != -1)
    {
        return false;
    }

    usuarios[cantidad] = nuevoUsuario;
    cantidad++;

    return true;
}

// Buscar un usuario por codigo
int GestionUsuarios::buscarUsuario(int codigo)
{
    for (int i = 0; i < cantidad; i++)
    {
        if (usuarios[i].getCodigo() == codigo)
        {
            return i;
        }
    }

    return -1;
}

// Eliminar un usuario
bool GestionUsuarios::eliminarUsuario(int codigo)
{
    int posicion = buscarUsuario(codigo);

    if (posicion == -1)
    {
        return false;
    }

    for (int i = posicion; i < cantidad - 1; i++)
    {
        usuarios[i] = usuarios[i + 1];
    }

    cantidad--;

    return true;
}

// Consultar cantidad de usuarios
int GestionUsuarios::getCantidad()
{
    return cantidad;
}

// Obtener un usuario por posicion
Usuario GestionUsuarios::getUsuario(int posicion)
{
    return usuarios[posicion];
}
