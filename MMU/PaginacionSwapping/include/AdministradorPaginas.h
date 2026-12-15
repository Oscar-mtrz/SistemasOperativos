#ifndef ADMINISTRADOR_PAGINAS_H
#define ADMINISTRADOR_PAGINAS_H

#include "TablaPaginas.h"
#include "ReemplazoFIFO.h"

class AdministradorPaginas {
private:
    GestorTablasPaginas& gestor;
    ReemplazoFIFO fifo;

public:
    // CONSTRUCTOR
    AdministradorPaginas(GestorTablasPaginas& gestorTablas);

    // ASIGNAR Y LIBERAR
    bool asignarMarco(int pid, int numeroPagina, int numeroMarco);
    bool enviarASwap(int pid, int numeroPagina, int bloqueSwap);
    bool recuperarDeSwap(int pid, int numeroPagina, int numeroMarco);
    bool liberarPagina(int pid, int numeroPagina);
    bool consultarVictimaFIFO(ReferenciaPagina& victima);
    void mostrarFIFO();
};

#endif