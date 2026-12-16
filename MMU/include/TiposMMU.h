#ifndef TIPOS_MMU_H
#define TIPOS_MMU_H

#include <vector>
#include <string>

const int tamanio_pagina_MB = 1;
const int tamanio_ram_MB = 64;
const int tamanio_swap_MB = 128;

const int total_marcos = tamanio_ram_MB / tamanio_pagina_MB;
const int total_bloques_swap = tamanio_swap_MB / tamanio_pagina_MB;

enum class ubicacionPagina{
    SIN_ASIGNAR, RAM, SWAP
};

// Estados del flujo general del proyecto
namespace EstadoProceso {
    inline const std::string NEW = "New";
    inline const std::string READY = "Ready";
    inline const std::string RUNNING = "Running";
    inline const std::string WAITING = "Waiting";
    inline const std::string TERMINATED = "Terminated";
    inline const std::string ZOMBIE = "Zombie";

    inline const std::string MEMORY_PENDING = "Memory Pending";
}

#endif