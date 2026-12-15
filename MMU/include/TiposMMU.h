#ifndef TIPOS_MMU_H
#define TIPOS_MMU_H

#include <vector>
#include <string>

const int tamanio_pagina_MB = 64;
const int tamanio_ram_MB = 1024;
const int total_marcos = tamanio_ram_MB / tamanio_pagina_MB;

// Cantidad de bloques (de tamanio_pagina_MB) disponibles en el area de swap.
const int TOTAL_BLOQUES_SWAP = 64;

// Estados del flujo general del proyecto (los comparte PCB y MMU).
namespace EstadoProceso {
    inline const std::string NEW        = "New";
    inline const std::string READY      = "Ready";
    inline const std::string RUNNING    = "Running";
    inline const std::string WAITING    = "Waiting";
    inline const std::string TERMINATED = "Terminated";
    inline const std::string ZOMBIE     = "Zombie";

    // Descripcion que se agrega al estado Waiting cuando no hay memoria.
    inline const std::string MEMORY_PENDING = "Memory Pending";
}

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