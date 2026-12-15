#ifndef ADMINISTRADOR_PAGINAS_H
#define ADMINISTRADOR_PAGINAS_H

#include "TablaPaginas.h"
#include "MemoriaPrincipal.h"

class AdministradorPaginas {
private:
    GestorTablasPaginas& gestor;
    MemoriaPrincipal& memoria;

public:
    // CONSTRUCTOR
    AdministradorPaginas(GestorTablasPaginas& gestorTablas,
                         MemoriaPrincipal& memoriaPrincipal);

    // ASIGNAR Y LIBERAR
    bool asignarMarco(int pid, int numeroPagina);
    bool enviarASwap(int pid, int numeroPagina, int bloqueSwap);
    bool recuperarDeSwap(int pid, int numeroPagina);
    bool liberarPagina(int pid, int numeroPagina);
};

#endif