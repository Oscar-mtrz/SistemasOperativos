#include <iostream>
#include <cassert>
#include "FIFO.h"

int main() {
    FIFO fifo;

    // Prueba 1: Cola vacia.
    assert(fifo.estaVacia());
    assert(fifo.desencolar() == -1);
    assert(fifo.siguiente() == -1);
    std::cout << "Prueba 1: Correcta\n";

    // Prueba 2: Agregar procesos.
    fifo.encolar(1);
    fifo.encolar(2);
    fifo.encolar(3);
    assert(!fifo.estaVacia());
    assert(fifo.siguiente() == 1);
    std::cout << "Prueba 2: Correcta\n";

    // Prueba 3: Evitar duplicados y PID invalidos.
    fifo.encolar(2);
    fifo.encolar(-1);
    fifo.encolar(0);
    assert(fifo.contiene(2));
    assert(!fifo.contiene(-1));
    assert(!fifo.contiene(0));
    fifo.mostrarCola();
    std::cout << "Prueba 3: Correcta\n";

    // Prueba 4: Respetar el orden FIFO.
    assert(fifo.desencolar() == 1);
    assert(fifo.desencolar() == 2);
    assert(fifo.desencolar() == 3);
    assert(fifo.estaVacia());
    std::cout << "Prueba 4: Correcta\n";

    // Prueba 5: Llegada de nuevos procesos.
    fifo.encolar(4);
    fifo.encolar(5);
    assert(fifo.desencolar() == 4);
    fifo.encolar(6);
    assert(fifo.desencolar() == 5);
    assert(fifo.desencolar() == 6);
    assert(fifo.estaVacia());
    std::cout << "Prueba 5: Correcta\n";

    std::cout << "\nTodas las pruebas fueron exitosas.\n";

    return 0;
}
