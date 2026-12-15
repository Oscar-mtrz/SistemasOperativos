#include "CPU.h"
#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <string>
#include <thread>
#include <chrono>

using namespace std;

// Colores de la terminal
const string RESET = "\033[0m";
const string CYAN = "\033[36m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string BLUE = "\033[34m";
const string GRAY = "\033[90m";
const string BOLD = "\033[1m";

// Limpiar pantalla
void limpiarPantalla() {
    cout << flush;
    std::system("clear");
}

// Dibujar barra de progreso
void barraProgreso(int total, int restantes) {
    int porcentaje = (total - restantes) * 100 / total;
    int bloques = porcentaje / 5;

    cout << GREEN << "[";

    for (int i = 0; i < 20; i++) {
        cout << (i < bloques ? "#" : "-");
    }

    cout << "] " << setw(3) << porcentaje << "%" << RESET;
}

// Mostrar informacion de un proceso
void mostrarProceso(AdministradorPCB& pcb, int pid, int total) {

    Proceso* p = pcb.buscarProceso(pid);

    if (p == nullptr) {
        return;
    }

    cout << "\n  PID: " << pid << " | " << BOLD << p->nombre << RESET;

    if (p->ticksRestantes == 0) {
        cout << GREEN << " [TERMINATED]";
    } else if (p->estado == Estado::RUNNING) {
        cout << YELLOW << " [RUNNING]";
    } else {
        cout << BLUE << " [READY]";
    }

    cout << RESET << "\n  ";

    barraProgreso(total, p->ticksRestantes);

    cout << "\n  Ticks restantes: " << p->ticksRestantes << "\n";
}

// Panel principal
void mostrarPanel(CPU& cpu, AdministradorPCB& pcb, int p1, int p2, int p3) {

    limpiarPantalla();

    cout << CYAN << BOLD;
    cout << "================================================\n";
    cout << "           SIMULADOR DE CPU - FIFO              \n";
    cout << "              SISTEMAS OPERATIVOS               \n";
    cout << "================================================\n";
    cout << RESET;

    cout << "\n  Reloj de CPU: " << CYAN << cpu.obtenerTicksTotales() << " / 12" << RESET << "\n";

    cout << "  Estado: ";

    if (cpu.estaLibre()) {
        cout << GREEN << "LIBRE";
    } else {
        cout << YELLOW << "EN EJECUCION";
        cout << " | PID: " << cpu.obtenerPidActual();
    }

    cout << RESET << "\n";

    cout << GRAY;
    cout << "\n------------------------------------------------\n";
    cout << RESET;

    mostrarProceso(pcb, p1, 5);
    mostrarProceso(pcb, p2, 3);
    mostrarProceso(pcb, p3, 4);


    cout << CYAN << BOLD;
    cout << "\n  COLA DE ESPERA FIFO\n";
    cout << RESET;

    int pids[] = {p1, p2, p3};
    bool colaVacia = true;

    cout << "  ";

    for (int pid : pids) {
        Proceso* p = pcb.buscarProceso(pid);

        if (p != nullptr && p->estado == Estado::READY) {

            if (!colaVacia) {
                cout << " -> ";
            }

            cout << BLUE << "[" << p->nombre << " | P" << pid << "]" << RESET;

            colaVacia = false;
        }
    }

    if (colaVacia) {
        cout << GRAY << "Cola vacia" << RESET;
    }

    cout << "\n";


    cout << GRAY;
    cout << "\n------------------------------------------------\n";
    cout << RESET;

    if (!cpu.hayProcesosPendientes()) {
        cout << GREEN << BOLD;
        cout << "\n  SIMULACION FINALIZADA CORRECTAMENTE\n";
        cout << "  Ticks ejecutados: " << cpu.obtenerTicksTotales() << "\n";
        cout << RESET;
    } else {
        cout << YELLOW;
        cout << "\n  Simulacion en curso...\n";
        cout << RESET;
    }

    cout << CYAN;
    cout << "\n================================================\n";
    cout << RESET << flush;
}

int main() {

    AdministradorPCB pcb;
    FIFO fifo;
    CPU cpu(pcb, fifo);

    // Crear procesos de prueba
    int p1 = pcb.crearProceso("Firefox", 128, 5, 1);
    int p2 = pcb.crearProceso("Excel", 64, 3, 1);
    int p3 = pcb.crearProceso("Chrome", 256, 4, 1);

    // Cambiar procesos a READY
    pcb.cambiarEstado(p1, Estado::READY);
    pcb.cambiarEstado(p2, Estado::READY);
    pcb.cambiarEstado(p3, Estado::READY);

    // Agregar procesos a la cola FIFO
    fifo.encolar(p1);
    fifo.encolar(p2);
    fifo.encolar(p3);

    mostrarPanel(cpu, pcb, p1, p2, p3);

    this_thread::sleep_for(chrono::milliseconds(700));

    // Ejecutar simulacion en tiempo real
    while (cpu.hayProcesosPendientes()) {

        cpu.ejecutarTick();

        mostrarPanel(cpu, pcb, p1, p2, p3);

        this_thread::sleep_for(
            chrono::milliseconds(700)
        );
    }

    return 0;
}