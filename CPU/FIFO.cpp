#include "FIFO.h"
#include <iostream>

// Agrega un proceso evitando duplicados.
void FIFO::encolar(int pid) {
    if (pid > 0 && !contiene(pid)) {
        cola.push(pid);
    }
}

// Retira y devuelve el primer proceso.
int FIFO::desencolar() {
    if (cola.empty()) {
        return -1;
    }

    int pid = cola.front();
    cola.pop();
    return pid;
}

// Consulta el siguiente proceso sin retirarlo.
int FIFO::siguiente() const {
    if (cola.empty()) {
        return -1;
    }

    return cola.front();
}

// Comprueba si la cola esta vacia.
bool FIFO::estaVacia() const {
    return cola.empty();
}

// Comprueba si un proceso ya existe en la cola.
bool FIFO::contiene(int pid) const {
    std::queue<int> copia = cola;

    while (!copia.empty()) {
        if (copia.front() == pid) {
            return true;
        }

        copia.pop();
    }

    return false;
}

// Muestra los procesos en espera.
void FIFO::mostrarCola() const {
    std::queue<int> copia = cola;

    std::cout << "Cola FIFO: ";

    while (!copia.empty()) {
        std::cout << "P" << copia.front() << " ";
        copia.pop();
    }

    std::cout << std::endl;
}
