
cmake_minimum_required(VERSION 3.21)

project(SistemaBiblioteca LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(SistemaBiblioteca
    main.cpp
    ventanaprincipal.h
    ventanaprincipal.cpp
    libro.h
    libro.cpp
    biblioteca.h
    biblioteca.cpp
    usuario.h
    usuario.cpp
    gestionusuarios.h
    gestionusuarios.cpp
    prestamo.h
    prestamo.cpp
    gestionprestamos.h
    gestionprestamos.cpp
)

target_link_libraries(SistemaBiblioteca PRIVATE Qt6::Widgets)
