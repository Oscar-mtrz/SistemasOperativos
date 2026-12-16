#ifndef CONTROLADOR_MMU_H
#define CONTROLADOR_MMU_H

#include "TiposMMU.h"
#include "TablaPaginas.h"
#include "AdministradorPaginas.h"
#include "ReemplazoFIFO.h"
#include "MemoriaPrincipal.h"

#include <string>
#include <vector>

struct SolicitudMMU {
    int pid;
    int memoriaMB;
    std::string estado;        // New, Ready, Running, Waiting, Terminated, Zombie
    std::string descripcion;   // Ej. "Memory Pending"
    std::string rutaArchivo;   // Archivo en Asignacion (vacio si ya se borro)
    int ticksRestantes;        // -1 si aun no se ha leido de Ejecucion
};

class ControladorMMU {
private:
    GestorTablasPaginas& gestor;
    AdministradorPaginas& administrador;
    MemoriaPrincipal& memoria;

    ReemplazoFIFO fifo;

    std::vector<int> bloquesSwap;
    std::vector<SolicitudMMU> solicitudes;

    // ---- Swap / reemplazo ----
    int buscarBloqueLibre();
    bool reemplazarPagina();

    // ---- Auxiliares de asignacion ----
    bool hayCapacidad(int memoriaMB) const;
    void revertirAsignacion(int pid);

    // ---- Carpeta Ejecucion ----
    bool leerEjecucion(const std::string& carpetaEjecucion, int pid,
                       std::string& estado, int& ticksRestantes) const;
    bool escribirEstadoEjecucion(const std::string& carpetaEjecucion, int pid,
                                 const std::string& estado,
                                 const std::string& descripcion);

public:
    ControladorMMU(GestorTablasPaginas& gestorTablas,
                   AdministradorPaginas& admin,
                   MemoriaPrincipal& memoriaPrincipal);

    // Paso 6: lee las solicitudes (PID status requiredMB) de la carpeta Asignacion.
    void leerAsignaciones(const std::string& carpeta);

    // Asigna paginas (RAM o swap). No cambia el estado del proceso.
    bool procesarSolicitud(int pid, int memoriaMB);

    // Pasos 11 y 13: revisa Ejecucion; libera Terminated y marca Zombie.
    void verificarEstadoProcesos(const std::string& carpetaEjecucion);
    void mostrarEstadoProcesos() const;

    void actualizarEstado(int pid, const std::string& estado,
                          const std::string& descripcion = "");

    void liberarProceso(int pid,
                        const std::string& estadoFinal = EstadoProceso::TERMINATED);

    // Un tick completo de la MMU (pasos 6, 7, 11, 12 y 13 del flujo).
    void ejecutarCicloMMU(const std::string& carpetaAsignacion,
                          const std::string& carpetaEjecucion);

    bool recuperarPagina(int pid, int numeroPagina);
    int obtenerBloquesSwapLibres() const;
    void mostrarEstadoSwap() const;
};

#endif
