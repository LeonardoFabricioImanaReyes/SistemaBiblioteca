
#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H

#include <QMainWindow>
#include "biblioteca.h"
#include "gestionusuarios.h"
#include "gestionprestamos.h"

class VentanaPrincipal : public QMainWindow
{
private:
    Biblioteca biblioteca;
    GestionUsuarios gestionUsuarios;
    GestionPrestamos gestionPrestamos;

public:
    VentanaPrincipal(QWidget *parent = nullptr);
};

#endif
