#ifndef PCB_H
#define PCB_H

#include <string>
#include <vector>

enum class Estado {
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
};

struct Proceso {

    int PID;
    int PPID;

    std::string nombre;

    int prioridad;

    int memoriaMB;

    int ticksRestantes;

    Estado estado;
};

class AdministradorPCB {
private:
    std::vector<Proceso> procesos;
    int siguientePID;

public:
    AdministradorPCB();

    int crearProceso(
        std::string nombre,
        int memoria,
        int ticks,
        int prioridad
    );

    void mostrarProcesos();

    bool finalizarProceso(int PID);

    Proceso* buscarProceso(int PID);

    void cambiarEstado(int PID, Estado nuevoEstado);

    bool existeProcesoActivo(std::string nombre);
    bool solicitarMemoria(int PID, const std::string& carpeta);
    bool publicarProceso(int PID, const std::string& carpetaAsignacion, const std::string& carpetaEjecucion);
    bool importarYPublicar(const std::string& archivoEntrada, const std::string& carpetaAsignacion, const std::string& carpetaEjecucion);
    const std::vector<Proceso>& obtenerProcesos() const;
};

#endif