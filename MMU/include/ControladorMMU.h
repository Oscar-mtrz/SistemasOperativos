
#ifndef CONTROLADOR_MMU_H
#define CONTROLADOR_MMU_H

#include "AdministradorPaginas.h"
#include "ReemplazoFIFO.h"
#include <string>
#include <vector>

struct SolicitudMMU {
    int pid;
    int memoriaMB;
    int ticks;
    std::string estado;
};

class ControladorMMU {
private:
    GestorTablasPaginas& gestor;
    AdministradorPaginas& administrador;
    ReemplazoFIFO fifo;

    std::vector<int> marcos;
    std::vector<int> bloquesSwap;
    std::vector<SolicitudMMU> solicitudes;

    int buscarMarcoLibre();
    int buscarBloqueLibre();
    bool reemplazarPagina();

public:
    ControladorMMU(GestorTablasPaginas& gestorTablas,
                   AdministradorPaginas& admin);

    void leerAsignaciones(const std::string& carpeta);
    bool procesarSolicitud(int pid, int memoriaMB);
    void verificarEstadoProcesos();
    void actualizarEstado(int pid, const std::string& estado);
    void liberarProceso(int pid);
    void ejecutarCicloMMU(const std::string& carpeta);
    bool recuperarPagina(int pid, int numeroPagina);
};

#endif
