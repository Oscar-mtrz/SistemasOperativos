#ifndef TABLA_PAGINAS_H
#define TABLA_PAGINAS_H

#include "TiposMMU.h"
#include <vector>

struct Pagina {
    int numeroPag;
    int numeroMarco;
    int bloqueSwap;
    int tamanioUtilizadoMB;
    ubicacionPagina ubicacion;

    Pagina(int numero)
        : numeroPag(numero),
          numeroMarco(-1),
          bloqueSwap(-1),
          tamanioUtilizadoMB(0),
          ubicacion(ubicacionPagina::SIN_ASIGNAR) {}
};

struct TablaPaginas {
    int pid;
    int memoriaMB;
    std::vector<Pagina> paginas;
};

class GestorTablasPaginas {
private:
    std::vector<TablaPaginas> tablas;

public:
    bool crearTabla(int pid, int memoriaMB);
    TablaPaginas* buscarTabla(int pid);
    bool eliminarTabla(int pid);
    void mostrarTabla(int pid);
};

#endif