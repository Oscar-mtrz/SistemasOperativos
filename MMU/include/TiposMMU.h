#ifndef TIPOS_MMU_H
#define TIPOS_MMU_H
#include <vector>

const int tamanio_pagina_MB=64;
const int tamanio_ram_MB=1024;
const int total_marcos=tamanio_ram_MB/tamanio_pagina_MB;

enum class ubicacionPagina{
    SIN_ASIGNAR, RAM, SWAP
};

struct Pagina{
    int numeroPag;
    int pid;
    ubicacionPagina ubicacion;
    int numeroMarco;
    int bloqueSwap;
    int tamanioUtilizadoMB;
};

struct TablaPaginas{
    int pid;
    std::vector<Pagina> paginas;
};

#endif