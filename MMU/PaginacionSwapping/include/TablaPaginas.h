#ifndef TABLA_PAGINAS_H
#define TABLA_PAGINAS_H

#include "TiposMMU.h"
#include <vector>

struct Pagina {
    int numeroPag;
    int numeroMarco;
    int bloqueSwap;
    ubicacionPagina ubicacion;

    Pagina(int numero);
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
};

#endif