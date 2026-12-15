#ifndef TABLA_PAGINAS_H
#define TABLA_PAGINAS_H

#include "TiposMMU.h"
#include <vector>

class GestorTablasPaginas{
    private:
    std::vector<TablaPaginas> tablas;

    public:
    bool crearTabla(int pid, int memoriaMB);
    TablaPaginas* buscarTabla(int pid);
    bool eliminarTabla(int pid);
    void mostrarTabla(int pid);
};

#endif