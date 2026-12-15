#ifndef TIPOS_MMU_H
#define TIPOS_MMU_H
#include <vector>

const int tamanio_pagina_MB = 1;
const int tamanio_ram_MB = 64;
const int tamanio_swap_MB = 128;

const int total_marcos = tamanio_ram_MB / tamanio_pagina_MB;
const int total_bloques_swap = tamanio_swap_MB / tamanio_pagina_MB;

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