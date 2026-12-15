
#ifndef PRESTAMO_H
#define PRESTAMO_H

class Prestamo
{
private:
    int codigoLibro;
    int codigoUsuario;
    bool activo;

public:
    Prestamo();

    void setDatos(int codLibro, int codUsuario);

    int getCodigoLibro();
    int getCodigoUsuario();
    bool getActivo();

    void setActivo(bool estado);
};

#endif
