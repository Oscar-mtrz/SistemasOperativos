#include "CPU.h"
#include <iostream>

CPU::CPU(AdministradorPCB& pcb, FIFO& planificador)
    : pcb(pcb), planificador(planificador) {

    pidActual = -1;
    ticksTotales = 0;
}

void CPU::ejecutarTick() {

    // Seleccionar un proceso si la CPU esta libre
    if (pidActual == -1) {

        while (!planificador.estaVacia()) {

            int pid = planificador.desencolar();
            Proceso* p = pcb.buscarProceso(pid);

            if (pid != 1 && p != nullptr &&
                p->estado == Estado::READY) {

                pidActual = pid;
                pcb.cambiarEstado(pidActual, Estado::RUNNING);

                break;
            }
        }
    }

    // Comprobar si hay un proceso activo
    if (pidActual == -1) {
        return;
    }

    Proceso* proceso = pcb.buscarProceso(pidActual);

    if (proceso == nullptr ||
        proceso->estado != Estado::RUNNING) {

        pidActual = -1;
        return;
    }

    // Ejecutar un tick
    if (proceso->ticksRestantes > 0) {

        proceso->ticksRestantes--;
        ticksTotales++;
    }

    // Finalizar el proceso
    if (proceso->ticksRestantes <= 0) {

        pcb.finalizarProceso(pidActual);
        pidActual = -1;
    }
}

void CPU::ejecutarCiclo() {

    while (hayProcesosPendientes()) {
        ejecutarTick();
    }
}

bool CPU::hayProcesosPendientes() const {

    return pidActual != -1 || !planificador.estaVacia();
}

void CPU::mostrarEstado() const {

    std::cout << "\n===== ESTADO DE CPU =====\n";
    std::cout << "Ticks totales: " << ticksTotales << "\n";

    if (estaLibre()) {
        std::cout << "CPU libre\n";
    } else {
        std::cout << "PID actual: " << pidActual << "\n";
    }

    std::cout << "=========================\n";
}

// Funciones para la interfaz visual

int CPU::obtenerPidActual() const {
    return pidActual;
}

int CPU::obtenerTicksTotales() const {
    return ticksTotales;
}

bool CPU::estaLibre() const {
    return pidActual == -1;
}