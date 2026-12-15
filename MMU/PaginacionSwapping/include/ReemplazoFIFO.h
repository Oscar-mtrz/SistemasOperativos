#ifndef REEMPLAZO_FIFO_H
#define REEMPLAZO_FIFO_H
#include <queue>

struct ReferenciaPagina{
    int pid;
    int numeroPagina;
};

class ReemplazoFIFO{
    private:
    std::queue<ReferenciaPagina> cola;

    public:
    bool registrarEntrada(int pid, int numeroPagina);
    bool obtenerVictima(ReferenciaPagina& victima);
    bool eliminarPagina(int pid, int numeroPagina);
    bool estaEnCola(int pid, int numeroPagina);
    void mostrarCola();
    bool consultarVictima(ReferenciaPagina& victima);
};

#endif