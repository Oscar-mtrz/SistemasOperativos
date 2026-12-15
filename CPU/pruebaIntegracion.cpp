
#include "PCB.h"
#include "FIFO.h"
#include "CPU.h"
#include <iostream>

int main() {

    // Crear los módulos
    AdministradorPCB pcb;
    FIFO fifo;
    CPU cpu(pcb, fifo);

    // Crear procesos
    int pid1 = pcb.crearProceso("Chrome", 200, 5, 1);
    int pid2 = pcb.crearProceso("Word", 100, 3, 2);
    int pid3 = pcb.crearProceso("Spotify", 150, 4, 1);

    // Pasar los procesos a READY y agregarlos a FIFO
    if (pid1 != -1) {
        pcb.cambiarEstado(pid1, Estado::READY);
        fifo.encolar(pid1);
    }

    if (pid2 != -1) {
        pcb.cambiarEstado(pid2, Estado::READY);
        fifo.encolar(pid2);
    }

    if (pid3 != -1) {
        pcb.cambiarEstado(pid3, Estado::READY);
        fifo.encolar(pid3);
    }

    // Mostrar estado inicial
    pcb.mostrarProcesos();
    fifo.mostrarCola();

    // Ejecutar CPU
    std::cout << "\nIniciando ejecucion...\n";

    while (cpu.hayProcesosPendientes()) {
        cpu.ejecutarTick();
        cpu.mostrarEstado();
    }

    // Mostrar resultados
    std::cout << "\nEjecucion terminada.\n";

    pcb.mostrarProcesos();
    cpu.mostrarEstado();

    return 0;
}