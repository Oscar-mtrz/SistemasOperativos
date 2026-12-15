#ifndef FIFO_H
#define FIFO_H

#include <queue>

class FIFO {
private:
    std::queue<int> cola;

public:
    void encolar(int pid);
    int desencolar();
    int siguiente() const;
    bool estaVacia() const;
    bool contiene(int pid) const;
    void mostrarCola() const;
};

#endif
