#ifndef PCB_H
#define PCB_H

#include <string>
#include <vector>

enum class Estado {
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
};

struct Proceso {

    int PID;
    int PPID;

    std::string nombre;

    int prioridad;

    int memoriaMB;

    int ticksRestantes;

    Estado estado;
};

#endif