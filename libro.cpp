
#include "libro.h"

using namespace std;

// Constructor
Libro::Libro()
{
    codigo = 0;
    titulo = "";
    autor = "";
    anio = 0;
    disponible = true;
}

// Asignar datos al libro
void Libro::setDatos(int cod, string tit, string aut, int an)
{
    codigo = cod;
    titulo = tit;
    autor = aut;
    anio = an;
}

// Consultar atributos
int Libro::getCodigo()
{
    return codigo;
}

string Libro::getTitulo()
{
    return titulo;
}

string Libro::getAutor()
{
    return autor;
}

int Libro::getAnio()
{
    return anio;
}

bool Libro::getDisponible()
{
    return disponible;
}

void Libro::setDisponible(bool estado)
{
    disponible = estado;
}