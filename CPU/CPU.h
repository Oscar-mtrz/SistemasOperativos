#ifndef CPU_H
#define CPU_H

#include "PCB.h"
#include "FIFO.h"

class CPU {
private:
    AdministradorPCB& pcb;
    FIFO& planificador;

    int pidActual;
    int ticksTotales;

public:
    CPU(AdministradorPCB& pcb, FIFO& planificador);

    void ejecutarTick();
    void ejecutarCiclo();
    bool hayProcesosPendientes() const;
    void mostrarEstado() const;

    // Consultas para la interfaz visual
    int obtenerPidActual() const;
    int obtenerTicksTotales() const;
    bool estaLibre() const;
};

#endif