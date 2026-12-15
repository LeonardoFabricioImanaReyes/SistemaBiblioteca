
#include "ventanaprincipal.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QStackedWidget>

#include <QLineEdit>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QHeaderView>
#include <QFormLayout>

VentanaPrincipal::VentanaPrincipal(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Sistema de Biblioteca");
    resize(1000, 650);

    // Widget central
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    // Layout principal
    QHBoxLayout *layoutPrincipal = new QHBoxLayout(central);

    // Menu lateral
    QFrame *menuLateral = new QFrame();
    menuLateral->setFixedWidth(200);
    menuLateral->setStyleSheet("background-color: #c29556;");

    QVBoxLayout *layoutMenu = new QVBoxLayout(menuLateral);

    // Titulo del menu
    QLabel *titulo = new QLabel("BIBLIOTECA");
    titulo->setStyleSheet("color: white; font-size: 20px; font-weight: bold;");

    layoutMenu->addWidget(titulo);

    // Botones del menu
    QPushButton *btnInicio = new QPushButton("Inicio");
    QPushButton *btnLibros = new QPushButton("Libros");
    QPushButton *btnUsuarios = new QPushButton("Usuarios");
    QPushButton *btnPrestamos = new QPushButton("Prestamos");
    QPushButton *btnDevoluciones = new QPushButton("Devoluciones");

    layoutMenu->addWidget(btnInicio);
    layoutMenu->addWidget(btnLibros);
    layoutMenu->addWidget(btnUsuarios);
    layoutMenu->addWidget(btnPrestamos);
    layoutMenu->addWidget(btnDevoluciones);

    layoutMenu->addStretch();

    // Panel de contenido
    QWidget *panelContenido = new QWidget();

    QVBoxLayout *layoutContenido = new QVBoxLayout(panelContenido);
    QStackedWidget *pantallas = new QStackedWidget();

    // Crear las pantallas
    QWidget *pantallaInicio = new QWidget();

    QVBoxLayout *layoutInicio = new QVBoxLayout(pantallaInicio);
    QLabel *tituloInicio = new QLabel("Panel de Inicio");
    tituloInicio->setStyleSheet("font-size: 24px; font-weight: bold;");
    layoutInicio->addWidget(tituloInicio);
    QLabel *lblLibrosDisponibles = new QLabel("Libros disponibles: 0");
    QLabel *lblLibrosPrestados = new QLabel("Libros prestados: 0");
    QLabel *lblTotalPrestamos = new QLabel("Prestamos registrados: 0");

    layoutInicio->addWidget(lblLibrosDisponibles);
    layoutInicio->addWidget(lblLibrosPrestados);
    layoutInicio->addWidget(lblTotalPrestamos);
    auto actualizarEstadisticas = [this, lblLibrosDisponibles, lblLibrosPrestados, lblTotalPrestamos]() {

        int librosDisponibles = 0;
        int librosPrestados = 0;

        for (int i = 0; i < biblioteca.getCantidad(); i++)
        {
            Libro libro = biblioteca.getLibro(i);

            if (libro.getDisponible())
            {
                librosDisponibles++;
            }
            else
            {
                librosPrestados++;
            }
        
        }

        int totalPrestamos = gestionPrestamos.getCantidad();

        lblLibrosDisponibles->setText("Libros disponibles: " + QString::number(librosDisponibles));
        lblLibrosPrestados->setText("Libros prestados: " + QString::number(librosPrestados));
        lblTotalPrestamos->setText("Prestamos registrados: " + QString::number(totalPrestamos));
    };

actualizarEstadisticas();

    QWidget *pantallaLibros = new QWidget();


    // Contenido de la pantalla Libros
    QVBoxLayout *layoutLibros = new QVBoxLayout(pantallaLibros);

    // Titulo
    QLabel *tituloLibros = new QLabel("Gestion de Libros");
    tituloLibros->setStyleSheet("font-size: 24px; font-weight: bold;");
    layoutLibros->addWidget(tituloLibros);

    // Formulario
    QFormLayout *formularioLibros = new QFormLayout();

    // Campos de entrada
    QLineEdit *txtCodigo = new QLineEdit();
    QLineEdit *txtTitulo = new QLineEdit();
    QLineEdit *txtAutor = new QLineEdit();
    QLineEdit *txtAnio = new QLineEdit();
    QLineEdit *txtBuscarLibro = new QLineEdit();
    txtBuscarLibro->setPlaceholderText("Codigo del libro a buscar");

    // Agregar campos al formulario
    formularioLibros->addRow("Codigo:", txtCodigo);
    formularioLibros->addRow("Titulo:", txtTitulo);
    formularioLibros->addRow("Autor:", txtAutor);
    formularioLibros->addRow("Anio:", txtAnio);

    layoutLibros->addLayout(formularioLibros);
    layoutLibros->addWidget(txtBuscarLibro);

    // Boton registrar
    QPushButton *btnRegistrarLibro = new QPushButton("Registrar libro");
    QPushButton *btnOrdenarLibros = new QPushButton("Ordenar por año");
    QPushButton *btnBuscarLibro = new QPushButton("Buscar libro");
    QPushButton *btnBuscarRecursivo = new QPushButton("Buscar libro (recursivo)");
    QPushButton *btnEliminarLibro = new QPushButton("Eliminar libro");
    layoutLibros->addWidget(btnRegistrarLibro);
    layoutLibros->addWidget(btnOrdenarLibros);
    layoutLibros->addWidget(btnBuscarLibro);
    layoutLibros->addWidget(btnBuscarRecursivo);
    layoutLibros->addWidget(btnEliminarLibro);
    // Tabla de libros
    QTableWidget *tablaLibros = new QTableWidget();

    tablaLibros->setColumnCount(5);
    tablaLibros->setHorizontalHeaderLabels({
        "Codigo", "Titulo", "Autor", "Anio", "Estado"
    });

    tablaLibros->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    layoutLibros->addWidget(tablaLibros);


    connect(btnRegistrarLibro, &QPushButton::clicked, this,
        [this, txtCodigo, txtTitulo, txtAutor, txtAnio, tablaLibros, actualizarEstadisticas]()
    {
        // Validar que los campos no esten vacios
        if (txtCodigo->text().isEmpty() ||
            txtTitulo->text().isEmpty() ||
            txtAutor->text().isEmpty() ||
            txtAnio->text().isEmpty())
        {
            QMessageBox::warning(this, "Error", "Completa todos los campos.");
            return;
        }

        // Convertir codigo y anio a numeros
        bool codigoValido;
        bool anioValido;

        int codigo = txtCodigo->text().toInt(&codigoValido);
        int anio = txtAnio->text().toInt(&anioValido);

        if (!codigoValido || !anioValido || codigo <= 0 || anio <= 0)
        {
            QMessageBox::warning(this, "Error", "Codigo y anio deben ser numeros validos.");
            return;
        }

        // Crear el objeto libro
        Libro nuevoLibro;
        nuevoLibro.setDatos(
            codigo,
            txtTitulo->text().toStdString(),
            txtAutor->text().toStdString(),
            anio
        );

        // Registrar el libro en la biblioteca
        if (!biblioteca.registrarLibro(nuevoLibro))
        {
            QMessageBox::warning(this, "Error", "No se pudo registrar. Codigo duplicado o biblioteca llena.");
            return;
        }
        actualizarEstadisticas();

        // Actualizar la tabla
        tablaLibros->setRowCount(biblioteca.getCantidad());

        for (int i = 0; i < biblioteca.getCantidad(); i++)
        {
            Libro libro = biblioteca.getLibro(i);

            tablaLibros->setItem(i, 0, new QTableWidgetItem(QString::number(libro.getCodigo())));
            tablaLibros->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(libro.getTitulo())));
            tablaLibros->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(libro.getAutor())));
            tablaLibros->setItem(i, 3, new QTableWidgetItem(QString::number(libro.getAnio())));
            tablaLibros->setItem(i, 4, new QTableWidgetItem("Disponible"));
        }
    

        // Limpiar los campos
        txtCodigo->clear();
        txtTitulo->clear();
        txtAutor->clear();
        txtAnio->clear();

        QMessageBox::information(this, "Exito", "Libro registrado correctamente.");
    });

    connect(btnOrdenarLibros, &QPushButton::clicked, this, [this, tablaLibros]() {
        biblioteca.ordenarLibrosPorAnio();
        
        tablaLibros->setRowCount(0);
        for (int i = 0; i < biblioteca.getCantidad(); i++)
        {
            Libro libro = biblioteca.getLibro(i);

            int fila = tablaLibros->rowCount();
            tablaLibros->insertRow(fila);

            tablaLibros->setItem(fila, 0, new QTableWidgetItem(QString::number(libro.getCodigo())));
            tablaLibros->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(libro.getTitulo())));
            tablaLibros->setItem(fila, 2, new QTableWidgetItem(QString::fromStdString(libro.getAutor())));
            tablaLibros->setItem(fila, 3, new QTableWidgetItem(QString::number(libro.getAnio())));
            tablaLibros->setItem(fila, 4, new QTableWidgetItem(libro.getDisponible() ? "Disponible" : "Prestado"));
        }
    });

    connect(btnBuscarLibro, &QPushButton::clicked, this, [this, txtBuscarLibro]() {

        int codigo = txtBuscarLibro->text().toInt();

        int posicion = biblioteca.buscarLibro(codigo);

        if (posicion == -1)
        {
            QMessageBox::warning(this, "Error", "No se encontro el libro.");
            return;
        }

        Libro libro = biblioteca.getLibro(posicion);

        QMessageBox::information(this, "Libro encontrado",
            "Titulo: " + QString::fromStdString(libro.getTitulo()) +
            "\nAutor: " + QString::fromStdString(libro.getAutor()) +
            "\nAnio: " + QString::number(libro.getAnio()));
    });

    connect(btnBuscarRecursivo, &QPushButton::clicked, this, [this, txtBuscarLibro]() {
        int codigo = txtBuscarLibro->text().toInt();

        int posicion = biblioteca.buscarLibroRecursivo(codigo);

        if (posicion == -1)
        {
            QMessageBox::warning(this, "Error", "No se encontro el libro.");
            return;
        }

        Libro libro = biblioteca.getLibro(posicion);

        QMessageBox::information(this, "Libro encontrado (recursivo)",
            "Titulo: " + QString::fromStdString(libro.getTitulo()) +
            "\nAutor: " + QString::fromStdString(libro.getAutor()) +
            "\nAnio: " + QString::number(libro.getAnio()));
    });

    connect(btnEliminarLibro, &QPushButton::clicked, this, [this, txtBuscarLibro, tablaLibros, actualizarEstadisticas]() {
        int codigo = txtBuscarLibro->text().toInt();

        if (codigo == 0)
        {
            QMessageBox::warning(this, "Error", "Ingrese un codigo valido.");
            return;
        }

        int posicion = biblioteca.buscarLibro(codigo);

        if (posicion == -1)
        {
            QMessageBox::warning(this, "Error", "No se encontro el libro.");
            return;
        }

        Libro libro = biblioteca.getLibro(posicion);

        if (!libro.getDisponible())
        {
            QMessageBox::warning(this, "Error", "No se puede eliminar un libro que esta prestado.");
            return;
        }

        QMessageBox::StandardButton respuesta = QMessageBox::question(
            this,
            "Confirmar eliminacion",
            "¿Esta seguro de eliminar el libro " +
            QString::fromStdString(libro.getTitulo()) + "?",
            QMessageBox::Yes | QMessageBox::No
        );

        if (respuesta == QMessageBox::No)
        {
            return;
        }

        biblioteca.eliminarLibro(codigo);
        actualizarEstadisticas();

        tablaLibros->setRowCount(0);

        for (int i = 0; i < biblioteca.getCantidad(); i++)
        {
            Libro libroActual = biblioteca.getLibro(i);

            int fila = tablaLibros->rowCount();
            tablaLibros->insertRow(fila);

            tablaLibros->setItem(fila, 0, new QTableWidgetItem(QString::number(libroActual.getCodigo())));
            tablaLibros->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(libroActual.getTitulo())));
            tablaLibros->setItem(fila, 2, new QTableWidgetItem(QString::fromStdString(libroActual.getAutor())));
            tablaLibros->setItem(fila, 3, new QTableWidgetItem(QString::number(libroActual.getAnio())));
            tablaLibros->setItem(fila, 4, new QTableWidgetItem(libroActual.getDisponible() ? "Disponible" : "Prestado"));
        }

        QMessageBox::information(this, "Exito", "Libro eliminado correctamente.");
    });


    QWidget *pantallaUsuarios = new QWidget();
    // Contenido de la pantalla Usuarios
    QVBoxLayout *layoutUsuarios = new QVBoxLayout(pantallaUsuarios);

    // Titulo
    QLabel *tituloUsuarios = new QLabel("Gestion de Usuarios");
    tituloUsuarios->setStyleSheet("font-size: 24px; font-weight: bold;");
    layoutUsuarios->addWidget(tituloUsuarios);

    // Formulario
    QFormLayout *formularioUsuarios = new QFormLayout();

    // Campos de entrada
    QLineEdit *txtCodigoUsuario = new QLineEdit();
    QLineEdit *txtNombreUsuario = new QLineEdit();
    QLineEdit *txtTelefonoUsuario = new QLineEdit();

    // Agregar campos al formulario
    formularioUsuarios->addRow("Codigo:", txtCodigoUsuario);
    formularioUsuarios->addRow("Nombre:", txtNombreUsuario);
    formularioUsuarios->addRow("Telefono:", txtTelefonoUsuario);

    layoutUsuarios->addLayout(formularioUsuarios);

    // Boton registrar
    QPushButton *btnRegistrarUsuario = new QPushButton("Registrar usuario");
    layoutUsuarios->addWidget(btnRegistrarUsuario);

    // Tabla de usuarios
    QTableWidget *tablaUsuarios = new QTableWidget();

    tablaUsuarios->setColumnCount(3);
    tablaUsuarios->setHorizontalHeaderLabels({
        "Codigo", "Nombre", "Telefono"
    });

    tablaUsuarios->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    layoutUsuarios->addWidget(tablaUsuarios);
   
    connect(btnRegistrarUsuario, &QPushButton::clicked, this,
        [this, txtCodigoUsuario, txtNombreUsuario, txtTelefonoUsuario, tablaUsuarios]()
    {
        // Validar campos vacios
        if (txtCodigoUsuario->text().isEmpty() ||
            txtNombreUsuario->text().isEmpty() ||
            txtTelefonoUsuario->text().isEmpty())
        {
            QMessageBox::warning(this, "Error", "Completa todos los campos.");
            return;
        }

        // Convertir codigo a numero
        bool codigoValido;
        int codigo = txtCodigoUsuario->text().toInt(&codigoValido);

        if (!codigoValido || codigo <= 0)
        {
            QMessageBox::warning(this, "Error", "El codigo debe ser un numero valido.");
            return;
        }

        // Crear objeto usuario
        Usuario nuevoUsuario;
        nuevoUsuario.setDatos(
            codigo,
            txtNombreUsuario->text().toStdString(),
            txtTelefonoUsuario->text().toStdString()
        );

        // Registrar usuario
        if (!gestionUsuarios.registrarUsuario(nuevoUsuario))
        {
            QMessageBox::warning(this, "Error", "No se pudo registrar. Codigo duplicado o lista llena.");
            return;
        }
    

        // Actualizar tabla
        tablaUsuarios->setRowCount(gestionUsuarios.getCantidad());

        for (int i = 0; i < gestionUsuarios.getCantidad(); i++)
        {
            Usuario usuario = gestionUsuarios.getUsuario(i);

            tablaUsuarios->setItem(i, 0, new QTableWidgetItem(QString::number(usuario.getCodigo())));
            tablaUsuarios->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(usuario.getNombre())));
            tablaUsuarios->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(usuario.getTelefono())));
        }

        // Limpiar campos
        txtCodigoUsuario->clear();
        txtNombreUsuario->clear();
        txtTelefonoUsuario->clear();

        QMessageBox::information(this, "Exito", "Usuario registrado correctamente.");
    });




    QWidget *pantallaPrestamos = new QWidget();

    // Pantalla de prestamos
    QVBoxLayout *layoutPrestamos = new QVBoxLayout(pantallaPrestamos);



    QLabel *tituloPrestamos = new QLabel("Registrar prestamos");
    tituloPrestamos->setStyleSheet("font-size: 22px; font-weight: bold;");

    QLineEdit *txtCodigoLibroPrestamo = new QLineEdit();
    txtCodigoLibroPrestamo->setPlaceholderText("Codigo del libro");

    QLineEdit *txtCodigoUsuarioPrestamo = new QLineEdit();
    txtCodigoUsuarioPrestamo->setPlaceholderText("Codigo del usuario");

    QPushButton *btnRegistrarPrestamo = new QPushButton("Registrar prestamo");

    QTableWidget *tablaPrestamos = new QTableWidget();


    tablaPrestamos->setColumnCount(5);

    QStringList encabezadosPrestamos;
    encabezadosPrestamos << "Codigo libro"
                         << "Titulo"
                         << "Codigo usuario"
                         << "Usuario"
                         << "Estado";

    tablaPrestamos->setHorizontalHeaderLabels(encabezadosPrestamos);
    tablaPrestamos->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    layoutPrestamos->addWidget(tituloPrestamos);
    layoutPrestamos->addWidget(txtCodigoLibroPrestamo);
    layoutPrestamos->addWidget(txtCodigoUsuarioPrestamo);
    layoutPrestamos->addWidget(btnRegistrarPrestamo);
    layoutPrestamos->addWidget(tablaPrestamos);
    layoutPrestamos->addStretch();

    connect(btnRegistrarPrestamo, &QPushButton::clicked, this,
        [this, txtCodigoLibroPrestamo, txtCodigoUsuarioPrestamo, tablaPrestamos, actualizarEstadisticas]()
    {
        if (txtCodigoLibroPrestamo->text().isEmpty() ||
            txtCodigoUsuarioPrestamo->text().isEmpty())
        {
            QMessageBox::warning(this, "Error", "Complete todos los campos.");
            return;
        }
    
        bool libroValido;
        bool usuarioValido;

        int codLibro = txtCodigoLibroPrestamo->text().toInt(&libroValido);
        int codUsuario = txtCodigoUsuarioPrestamo->text().toInt(&usuarioValido);

        if (!libroValido || !usuarioValido)
        {
            QMessageBox::warning(this, "Error", "Los codigos deben ser numeros.");
            return;
        }

        int posicionLibro = biblioteca.buscarLibro(codLibro);

        if (posicionLibro == -1)
        {
            QMessageBox::warning(this, "Error", "El libro no existe.");
            return;
        }
    

        if (gestionUsuarios.buscarUsuario(codUsuario) == -1)
        {
            QMessageBox::warning(this, "Error", "El usuario no existe.");
            return;
        }

        if (!biblioteca.getLibro(posicionLibro).getDisponible())
        {
            QMessageBox::warning(this, "Error", "El libro ya esta prestado.");
            return;
        }

        if (!gestionPrestamos.registrarPrestamo(codLibro, codUsuario))
        {
            QMessageBox::warning(this, "Error", "No se pudo registrar el prestamo.");
            return;
        }
    

        biblioteca.cambiarDisponibilidad(codLibro, false);
        actualizarEstadisticas();

        tablaPrestamos->setRowCount(0);
    for (int i = 0; i < gestionPrestamos.getCantidad(); i++)
    {
        Prestamo prestamo = gestionPrestamos.getPrestamo(i);

        int fila = tablaPrestamos->rowCount();
        tablaPrestamos->insertRow(fila);

        int posLibro = biblioteca.buscarLibro(prestamo.getCodigoLibro());
        int posUsuario = gestionUsuarios.buscarUsuario(prestamo.getCodigoUsuario());

        Libro libro = biblioteca.getLibro(posLibro);
        Usuario usuario = gestionUsuarios.getUsuario(posUsuario);

        tablaPrestamos->setItem(fila, 0, new QTableWidgetItem(QString::number(prestamo.getCodigoLibro())));
        tablaPrestamos->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(libro.getTitulo())));
        tablaPrestamos->setItem(fila, 2, new QTableWidgetItem(QString::number(prestamo.getCodigoUsuario())));
        tablaPrestamos->setItem(fila, 3, new QTableWidgetItem(QString::fromStdString(usuario.getNombre())));

        QString estado = prestamo.getActivo() ? "Prestado" : "Devuelto";

        tablaPrestamos->setItem(fila, 4, new QTableWidgetItem(estado));
    }


        txtCodigoLibroPrestamo->clear();
        txtCodigoUsuarioPrestamo->clear();

        QMessageBox::information(this, "Exito", "Prestamo registrado correctamente.");
    });

    QWidget *pantallaDevoluciones = new QWidget();
    // Pantalla de devoluciones
    QVBoxLayout *layoutDevoluciones = new QVBoxLayout(pantallaDevoluciones);

    QLabel *tituloDevoluciones = new QLabel("Registrar devolucion");
    tituloDevoluciones->setStyleSheet("font-size: 22px; font-weight: bold;");

    QLineEdit *txtCodigoLibroDevolucion = new QLineEdit();
    txtCodigoLibroDevolucion->setPlaceholderText("Codigo del libro");

    QPushButton *btnRegistrarDevolucion = new QPushButton("Registrar devolucion");

    layoutDevoluciones->addWidget(tituloDevoluciones);
    layoutDevoluciones->addWidget(txtCodigoLibroDevolucion);
    layoutDevoluciones->addWidget(btnRegistrarDevolucion);
    layoutDevoluciones->addStretch();

    connect(btnRegistrarDevolucion, &QPushButton::clicked, this,
        [this, txtCodigoLibroDevolucion, tablaPrestamos, actualizarEstadisticas]()
    {
        if (txtCodigoLibroDevolucion->text().isEmpty())
        {
            QMessageBox::warning(this, "Error", "Ingrese el codigo del libro.");
            return;
        }

        bool codigoValido;
        int codLibro = txtCodigoLibroDevolucion->text().toInt(&codigoValido);

        if (!codigoValido)
        {
            QMessageBox::warning(this, "Error", "El codigo debe ser un numero.");
            return;
        }

        if (biblioteca.buscarLibro(codLibro) == -1)
        {
            QMessageBox::warning(this, "Error", "El libro no existe.");
            return;
        }

        if (!gestionPrestamos.devolverLibro(codLibro))
        {
            QMessageBox::warning(this, "Error", "Este libro no tiene un prestamo activo.");
            return;
        }
    

        biblioteca.cambiarDisponibilidad(codLibro, true);
        actualizarEstadisticas();


        tablaPrestamos->setRowCount(0);
    for (int i = 0; i < gestionPrestamos.getCantidad(); i++)
    {
        Prestamo prestamo = gestionPrestamos.getPrestamo(i);

        int fila = tablaPrestamos->rowCount();
        tablaPrestamos->insertRow(fila);

        int posLibro = biblioteca.buscarLibro(prestamo.getCodigoLibro());
        int posUsuario = gestionUsuarios.buscarUsuario(prestamo.getCodigoUsuario());

        Libro libro = biblioteca.getLibro(posLibro);
        Usuario usuario = gestionUsuarios.getUsuario(posUsuario);

        tablaPrestamos->setItem(fila, 0, new QTableWidgetItem(QString::number(prestamo.getCodigoLibro())));
        tablaPrestamos->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(libro.getTitulo())));
        tablaPrestamos->setItem(fila, 2, new QTableWidgetItem(QString::number(prestamo.getCodigoUsuario())));
        tablaPrestamos->setItem(fila, 3, new QTableWidgetItem(QString::fromStdString(usuario.getNombre())));

        QString estado = prestamo.getActivo() ? "Prestado" : "Devuelto";

        tablaPrestamos->setItem(fila, 4, new QTableWidgetItem(estado));
    }


        txtCodigoLibroDevolucion->clear();

        QMessageBox::information(this, "Exito", "Libro devuelto correctamente.");
    });

    // Agregar las pantallas al QStackedWidget
    pantallas->addWidget(pantallaInicio);
    pantallas->addWidget(pantallaLibros);
    pantallas->addWidget(pantallaUsuarios);
    pantallas->addWidget(pantallaPrestamos);
    pantallas->addWidget(pantallaDevoluciones);

    layoutContenido->addWidget(pantallas);
    // Conectar botones con las pantallas
    connect(btnInicio, &QPushButton::clicked, this, [pantallas]() {
        pantallas->setCurrentIndex(0);
    });

    connect(btnLibros, &QPushButton::clicked, this, [pantallas]() {
        pantallas->setCurrentIndex(1);
    });

    connect(btnUsuarios, &QPushButton::clicked, this, [pantallas]() {
        pantallas->setCurrentIndex(2);
    });

    connect(btnPrestamos, &QPushButton::clicked, this, [pantallas]() {
        pantallas->setCurrentIndex(3);
    });

    connect(btnDevoluciones, &QPushButton::clicked, this, [pantallas]() {
        pantallas->setCurrentIndex(4);
    });


    // Agregar las dos zonas al layout principal
    layoutPrincipal->addWidget(menuLateral);
    layoutPrincipal->addWidget(panelContenido);
}
