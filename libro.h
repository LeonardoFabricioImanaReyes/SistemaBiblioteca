
#ifndef LIBRO_H
#define LIBRO_H

#include <string>

class Libro
{
private:
    int codigo;
    std::string titulo;
    std::string autor;
    int anio;
    bool disponible;

public:
    Libro();

    void setDatos(int cod, std::string tit, std::string aut, int an);
    
    int getCodigo();
    std::string getTitulo();
    std::string getAutor();
    int getAnio();
    bool getDisponible();
    void setDisponible(bool estado);
};

#endif
