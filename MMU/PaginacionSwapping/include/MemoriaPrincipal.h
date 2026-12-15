#ifndef MEMORIA_PRINCIPAL_H
#define MEMORIA_PRINCIPAL_H

#include "TiposMMU.h"
#include <vector>

struct Marco {
    int numeroMarco;
    int pidPropietario;
    int paginaAsociada;
    bool ocupado;
};

class MemoriaPrincipal {
private:
    int tamanioRAM;
    int tamanioPagina;
    int cantidadMarcos;

    std::vector<Marco> marcos;

public:
    // CONSTRUCTOR
    MemoriaPrincipal(int ramMB = tamanio_ram_MB,
                     int paginaMB = tamanio_pagina_MB);

    // INICIALIZAR
    void inicializarMemoria();

    // ASIGNAR Y LIBERAR
    bool asignarMarcos(int pid, int numeroPagina, int& numeroMarco);
    bool liberarMarcos(int pid, int numeroPagina);

    // CONSULTAS
    int obtenerMarcosLibres() const;
    void consultarMemoria() const;
};

#endif