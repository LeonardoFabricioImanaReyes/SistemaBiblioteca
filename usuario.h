
#ifndef USUARIO_H
#define USUARIO_H

#include <string>

class Usuario
{
private:
    int codigo;
    std::string nombre;
    std::string telefono;

public:
    Usuario();

    void setDatos(int cod, std::string nom, std::string tel);

    int getCodigo();
    std::string getNombre();
    std::string getTelefono();
};

#endif
