
#include "ControladorMMU.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <algorithm>

using namespace std;
namespace fs = std::filesystem;

const int TOTAL_MARCOS = 16;
const int TOTAL_BLOQUES_SWAP = 64;

ControladorMMU::ControladorMMU(
    GestorTablasPaginas& gestorTablas,
    AdministradorPaginas& admin
) : gestor(gestorTablas),
    administrador(admin),
    marcos(TOTAL_MARCOS, -1),
    bloquesSwap(TOTAL_BLOQUES_SWAP, -1) {
}

int ControladorMMU::buscarMarcoLibre() {
    for (int i = 0; i < TOTAL_MARCOS; i++) {
        if (marcos[i] == -1) {
            return i;
        }
    }
    return -1;
}

int ControladorMMU::buscarBloqueLibre() {
    for (int i = 0; i < TOTAL_BLOQUES_SWAP; i++) {
        if (bloquesSwap[i] == -1) {
            return i;
        }
    }
    return -1;
}

bool ControladorMMU::reemplazarPagina() {
    ReferenciaPagina victima;

    if (!fifo.obtenerVictima(victima)) {
        return false;
    }

    TablaPaginas* tabla = gestor.buscarTabla(victima.pid);

    if (tabla == nullptr ||
        victima.numeroPagina < 0 ||
        victima.numeroPagina >= static_cast<int>(tabla->paginas.size())) {
        return false;
    }

    Pagina& pagina = tabla->paginas[victima.numeroPagina];

    if (pagina.ubicacion != ubicacionPagina::RAM) {
        return false;
    }

    int bloque = buscarBloqueLibre();

    if (bloque == -1) {
        fifo.registrarEntrada(victima.pid, victima.numeroPagina);
        return false;
    }

    int marco = pagina.numeroMarco;

    if (!administrador.enviarASwap(
        victima.pid, victima.numeroPagina, bloque)) {
        fifo.registrarEntrada(victima.pid, victima.numeroPagina);
        return false;
    }

    marcos[marco] = -1;
    bloquesSwap[bloque] = victima.pid;

    return true;
}

bool ControladorMMU::recuperarPagina(int pid, int numeroPagina) {
    TablaPaginas* tabla = gestor.buscarTabla(pid);

    if (tabla == nullptr ||
        numeroPagina < 0 ||
        numeroPagina >= static_cast<int>(tabla->paginas.size())) {
        return false;
    }

    Pagina& pagina = tabla->paginas[numeroPagina];

    if (pagina.ubicacion != ubicacionPagina::SWAP) {
        return false;
    }

    int bloque = pagina.bloqueSwap;

    if (bloque < 0 || bloque >= TOTAL_BLOQUES_SWAP) {
        return false;
    }

    int marco = buscarMarcoLibre();

    while (marco == -1) {
        if (!reemplazarPagina()) {
            return false;
        }

        marco = buscarMarcoLibre();
    }

    if (!administrador.recuperarDeSwap(
        pid, numeroPagina, marco)) {
        return false;
    }

    bloquesSwap[bloque] = -1;
    marcos[marco] = pid;

    if (!fifo.registrarEntrada(pid, numeroPagina)) {
        return false;
    }

    return true;
}


void ControladorMMU::leerAsignaciones(const string& carpeta) {
    if (!fs::exists(carpeta)) {
        cout << "No existe la carpeta de asignaciones.\n";
        return;
    }

    for (const auto& archivo : fs::directory_iterator(carpeta)) {
        if (!archivo.is_regular_file()) {
            continue;
        }

        ifstream entrada(archivo.path());

        if (!entrada) {
            continue;
        }

        int pid, memoria, ticks;

        if (!(entrada >> pid >> memoria >> ticks)) {
            cout << "Solicitud invalida: "
                 << archivo.path().filename().string() << "\n";
            continue;
        }

        bool repetida = false;

        for (const auto& solicitud : solicitudes) {
            if (solicitud.pid == pid) {
                repetida = true;
                break;
            }
        }

        if (!repetida) {
            solicitudes.push_back({
                pid, memoria, ticks, "Pendiente"
            });
        }
    }
}

bool ControladorMMU::procesarSolicitud(int pid, int memoriaMB) {
    if (pid < 0 || memoriaMB <= 0) {
        return false;
    }

    if (!gestor.crearTabla(pid, memoriaMB)) {
        return false;
    }

    TablaPaginas* tabla = gestor.buscarTabla(pid);

    if (tabla == nullptr) {
        gestor.eliminarTabla(pid);
        return false;
    }

    for (int i = 0; i < static_cast<int>(tabla->paginas.size()); i++) {
        int marco = buscarMarcoLibre();

        while (marco == -1) {
            if (!reemplazarPagina()) {
                liberarProceso(pid);
                return false;
            }

            marco = buscarMarcoLibre();
        }

        if (!administrador.asignarMarco(pid, i, marco)) {
            liberarProceso(pid);
            return false;
        }

        marcos[marco] = pid;

        if (!fifo.registrarEntrada(pid, i)) {
            liberarProceso(pid);
            return false;
        }
    }

    actualizarEstado(pid, "En memoria");
    return true;
}

void ControladorMMU::verificarEstadoProcesos() {
    cout << "\n=== ESTADO DE LOS PROCESOS ===\n";

    for (const auto& solicitud : solicitudes) {
        cout << "PID: " << solicitud.pid
             << " | Memoria: " << solicitud.memoriaMB << " MB"
             << " | Ticks: " << solicitud.ticks
             << " | Estado: " << solicitud.estado << "\n";
    }
}

void ControladorMMU::actualizarEstado(
    int pid, const string& estado) {

    for (auto& solicitud : solicitudes) {
        if (solicitud.pid == pid) {
            solicitud.estado = estado;
            return;
        }
    }
}

void ControladorMMU::liberarProceso(int pid) {
    TablaPaginas* tabla = gestor.buscarTabla(pid);

    if (tabla == nullptr) {
        return;
    }

    for (int i = 0; i < static_cast<int>(tabla->paginas.size()); i++) {
        Pagina& pagina = tabla->paginas[i];

        fifo.eliminarPagina(pid, i);

        if (pagina.ubicacion == ubicacionPagina::RAM) {
            int marco = pagina.numeroMarco;

            if (marco >= 0 && marco < TOTAL_MARCOS) {
                marcos[marco] = -1;
            }
        }

        if (pagina.ubicacion == ubicacionPagina::SWAP) {
            int bloque = pagina.bloqueSwap;

            if (bloque >= 0 && bloque < TOTAL_BLOQUES_SWAP) {
                bloquesSwap[bloque] = -1;
            }
        }

        administrador.liberarPagina(pid, i);
    }

    gestor.eliminarTabla(pid);
    actualizarEstado(pid, "Terminado");

    cout << "Memoria liberada para PID " << pid << ".\n";
}

void ControladorMMU::ejecutarCicloMMU(const string& carpeta) {
    cout << "\n========== CICLO MMU ==========\n";

    leerAsignaciones(carpeta);

    for (const auto& solicitud : solicitudes) {
        if (solicitud.estado == "Pendiente") {
            cout << "\nProcesando PID " << solicitud.pid << "...\n";

            if (procesarSolicitud(
                solicitud.pid, solicitud.memoriaMB)) {
                cout << "Memoria asignada correctamente.\n";
            } else {
                actualizarEstado(solicitud.pid, "Error");
                cout << "No se pudo asignar memoria.\n";
            }
        }
    }

    verificarEstadoProcesos();

    cout << "\n========== FIN DEL CICLO ==========\n";
}
