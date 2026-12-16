#include "ControladorMMU.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <algorithm>
#include <regex>
#include <system_error>

using namespace std;
namespace fs = std::filesystem;
static string leerArchivoCompleto(const fs::path& ruta) {
    ifstream entrada(ruta);
    if (!entrada) {
        return "";
    }
    stringstream buffer;
    buffer << entrada.rdbuf();
    return buffer.str();
}
 
static bool extraerEntero(const string& texto, const string& clave, int& valor) {
    regex re("\"" + clave + "\"\\s*:\\s*(-?[0-9]+)");
    smatch coincidencia;
 
    if (regex_search(texto, coincidencia, re)) {
        valor = stoi(coincidencia[1].str());
        return true;
    }
    return false;
}
 
static bool extraerCadena(const string& texto, const string& clave, string& valor) {
    regex re("\"" + clave + "\"\\s*:\\s*\"([^\"]*)\"");
    smatch coincidencia;
 
    if (regex_search(texto, coincidencia, re)) {
        valor = coincidencia[1].str();
        return true;
    }
    return false;
}
 
// Busca el JSON del proceso en la carpeta Ejecucion.
// Lo identifica por el campo "pid" o, si no existe, porque el nombre
// del archivo sea exactamente el PID (por ejemplo 101.json).
static fs::path buscarArchivoEjecucion(const string& carpeta, int pid) {
    error_code ec;
 
    if (!fs::exists(carpeta, ec)) {
        return fs::path();
    }
 
    for (const auto& entrada : fs::directory_iterator(carpeta, ec)) {
        if (!entrada.is_regular_file() ||
            entrada.path().extension() != ".json") {
            continue;
        }
 
        int pidArchivo;
        string texto = leerArchivoCompleto(entrada.path());
 
        if (extraerEntero(texto, "pid", pidArchivo) && pidArchivo == pid) {
            return entrada.path();
        }
 
        if (entrada.path().stem().string() == to_string(pid)) {
            return entrada.path();
        }
    }
 
    return fs::path();
}

ControladorMMU::ControladorMMU(
    GestorTablasPaginas& gestorTablas,
    AdministradorPaginas& admin,
    MemoriaPrincipal& memoriaPrincipal
) : gestor(gestorTablas),
    administrador(admin),
    memoria(memoriaPrincipal),
    bloquesSwap(total_bloques_swap, -1) {
}
 
// ======================================================================
//  Swap y reemplazo de paginas (FIFO)
// ======================================================================
 
int ControladorMMU::buscarBloqueLibre() {
    for (int i = 0; i < total_bloques_swap; i++) {
        if (bloquesSwap[i] == -1) {
            return i;
        }
    }
    return -1;
}
 
// Saca una pagina de RAM hacia swap usando FIFO.
// Si la victima ya no esta en RAM (entrada vieja), la descarta y
// prueba con la siguiente.
bool ControladorMMU::reemplazarPagina() {
    // Si el swap esta lleno no tiene caso sacar nada de la cola FIFO.
    int bloque = buscarBloqueLibre();
 
    if (bloque == -1) {
        return false;
    }
 
    ReferenciaPagina victima;
 
    while (fifo.obtenerVictima(victima)) {
        TablaPaginas* tabla = gestor.buscarTabla(victima.pid);
 
        if (tabla == nullptr ||
            victima.numeroPagina < 0 ||
            victima.numeroPagina >= static_cast<int>(tabla->paginas.size())) {
            continue;   // entrada invalida: probamos con la siguiente
        }
 
        Pagina& pagina = tabla->paginas[victima.numeroPagina];
 
        if (pagina.ubicacion != ubicacionPagina::RAM || pagina.numeroMarco < 0) {
            continue;   // ya no esta en RAM: probamos con la siguiente
        }
 
        // Guardamos el marco antes de modificar la tabla.
        int marco = pagina.numeroMarco;
 
        // Enviamos la pagina al espacio de intercambio.
        if (!administrador.enviarASwap(
            victima.pid, victima.numeroPagina, bloque)) {
            fifo.registrarEntrada(victima.pid, victima.numeroPagina);
            return false;
        }
 
        // Liberamos el marco fisico en MemoriaPrincipal.
        if (!memoria.liberarMarcos(victima.pid, victima.numeroPagina)) {
            administrador.recuperarDeSwap(
                victima.pid, victima.numeroPagina, marco);
 
            fifo.registrarEntrada(victima.pid, victima.numeroPagina);
            return false;
        }
 
        bloquesSwap[bloque] = victima.pid;
        return true;
    }
 
    // La cola FIFO se agoto sin encontrar una victima valida.
    return false;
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
    if (bloque < 0 || bloque >= total_bloques_swap) {
    return false;
    }
 
    int marco;
 
    // Intentamos conseguir un marco fisico.
    while (!memoria.asignarMarcos(pid, numeroPagina, marco)) {
 
        // Si no hay espacio, reemplazamos otra pagina.
        if (!reemplazarPagina()) {
            return false;
        }
    }
 
    // Actualizamos la tabla para indicar que la pagina regreso a RAM.
    if (!administrador.recuperarDeSwap(pid, numeroPagina, marco)) {
        memoria.liberarMarcos(pid, numeroPagina);
        return false;
    }
 
    // Liberamos el bloque que estaba utilizando en SWAP.
    bloquesSwap[bloque] = -1;
 
    // Registramos nuevamente la pagina en FIFO.
    if (!fifo.registrarEntrada(pid, numeroPagina) &&
        !fifo.estaEnCola(pid, numeroPagina)) {
        return false;
    }
 
    return true;
}
 
int ControladorMMU::obtenerBloquesSwapLibres() const {
    int libres = 0;
 
    for (int bloque : bloquesSwap) {
        if (bloque == -1) {
            libres++;
        }
    }
 
    return libres;
}

void ControladorMMU::mostrarEstadoSwap() const {
    int total = total_bloques_swap;
    int libres = obtenerBloquesSwapLibres();
    int ocupados = total - libres;

    double porcentaje = (static_cast<double>(ocupados) / total) * 100.0;

    cout << "\n========== ESTADO DE SWAP ==========\n";
    cout << "Capacidad total: " << total << " MB\n";
    cout << "Bloques ocupados: " << ocupados << "\n";
    cout << "Bloques libres: " << libres << "\n";
    cout << "Porcentaje de ocupacion: " << porcentaje << "%\n";
    cout << "====================================\n";
}
 
// ======================================================================
//  Asignacion de memoria
// ======================================================================
 
// Cada pagina nueva ocupa un marco libre o un bloque de swap (cuando
// se expulsa otra pagina). Si no alcanza, no se toca nada.
bool ControladorMMU::hayCapacidad(int memoriaMB) const {
    int paginas = (memoriaMB + tamanio_pagina_MB - 1) / tamanio_pagina_MB;
 
    return paginas <= memoria.obtenerMarcosLibres() +
                      obtenerBloquesSwapLibres();
}
 
// Libera todo lo del proceso (RAM, swap, FIFO y tabla) SIN cambiar su estado.
void ControladorMMU::revertirAsignacion(int pid) {
    TablaPaginas* tabla = gestor.buscarTabla(pid);
 
    if (tabla == nullptr) {
        return;
    }
 
    for (int i = 0; i < static_cast<int>(tabla->paginas.size()); i++) {
        Pagina& pagina = tabla->paginas[i];
 
        // Eliminamos la pagina de la cola FIFO.
        fifo.eliminarPagina(pid, i);
 
        // Si esta en RAM, liberamos su marco fisico.
        if (pagina.ubicacion == ubicacionPagina::RAM) {
            memoria.liberarMarcos(pid, i);
        }
 
        // Si esta en SWAP, liberamos su bloque.
        if (pagina.ubicacion == ubicacionPagina::SWAP) {
            int bloque = pagina.bloqueSwap;
 
            if (bloque >= 0 && bloque < total_bloques_swap) {
                bloquesSwap[bloque] = -1;
            }
        }
 
        // Reiniciamos la informacion de la pagina.
        administrador.liberarPagina(pid, i);
    }
 
    // Eliminamos la tabla del proceso.
    gestor.eliminarTabla(pid);
}
 
bool ControladorMMU::procesarSolicitud(int pid, int memoriaMB) {
    if (pid < 0 || memoriaMB <= 0) {
        return false;
    }
 
    // El PID ya tiene memoria asignada.
    if (gestor.buscarTabla(pid) != nullptr) {
        return false;
    }
 
    // Validamos RAM + swap ANTES de expulsar paginas de otros procesos.
    if (!hayCapacidad(memoriaMB)) {
        return false;
    }
 
    if (!gestor.crearTabla(pid, memoriaMB)) {
        return false;
    }
 
    TablaPaginas* tabla = gestor.buscarTabla(pid);
 
    if (tabla == nullptr) {
        return false;
    }
 
    for (int i = 0; i < static_cast<int>(tabla->paginas.size()); i++) {
        int marco;
 
        // Intentamos asignar un marco fisico.
        while (!memoria.asignarMarcos(pid, i, marco)) {
 
            // Si no hay marcos libres, reemplazamos una pagina.
            if (!reemplazarPagina()) {
                revertirAsignacion(pid);
                return false;
            }
        }
 
        // Actualizamos la tabla de paginas.
        if (!administrador.asignarMarco(pid, i, marco)) {
            memoria.liberarMarcos(pid, i);
            revertirAsignacion(pid);
            return false;
        }
 
        // Registramos la pagina en FIFO.
        if (!fifo.registrarEntrada(pid, i)) {
            revertirAsignacion(pid);
            return false;
        }
    }
 
    return true;
}
 
void ControladorMMU::liberarProceso(int pid, const string& estadoFinal) {
    if (gestor.buscarTabla(pid) == nullptr) {
        return;
    }
 
    revertirAsignacion(pid);
    actualizarEstado(pid, estadoFinal);
 
    cout << "Memoria liberada para PID " << pid
         << " (" << estadoFinal << ").\n";
}
 
// ======================================================================
//  Carpeta Asignacion (entrada de la MMU)
// ======================================================================
 
// Formato de cada archivo: "PID status requiredMB"  (ej. "201 New 20")
void ControladorMMU::leerAsignaciones(const string& carpeta) {
    if (!fs::exists(carpeta)) {
        cout << "No existe la carpeta de asignaciones.\n";
        return;
    }
 
    // Orden determinista (el iterador del sistema no garantiza ninguno).
    vector<fs::path> archivos;
 
    for (const auto& archivo : fs::directory_iterator(carpeta)) {
        if (archivo.is_regular_file()) {
            archivos.push_back(archivo.path());
        }
    }
 
    sort(archivos.begin(), archivos.end());
 
    for (const auto& ruta : archivos) {
        ifstream entrada(ruta);
 
        if (!entrada) {
            continue;
        }
 
        int pid, memoriaMB;
        string status;
 
        if (!(entrada >> pid >> status >> memoriaMB) || memoriaMB <= 0) {
            cout << "Solicitud invalida: "
                 << ruta.filename().string() << "\n";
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
                pid, memoriaMB, EstadoProceso::NEW, "", ruta.string(), -1
            });
        }
    }
}
 
// ======================================================================
//  Carpeta Ejecucion (comunicacion con el PCB)
// ======================================================================
 
bool ControladorMMU::leerEjecucion(
    const string& carpetaEjecucion, int pid,
    string& estado, int& ticksRestantes) const {
 
    fs::path ruta = buscarArchivoEjecucion(carpetaEjecucion, pid);
 
    if (ruta.empty()) {
        return false;
    }
 
    string texto = leerArchivoCompleto(ruta);
 
    if (!extraerCadena(texto, "status", estado)) {
        return false;
    }
 
    if (!extraerEntero(texto, "ticksRemaining", ticksRestantes)) {
        ticksRestantes = -1;   // el campo no existe: no se puede decidir Zombie
    }
 
    return true;
}
 
// Cambia "status" (y "statusDescription" si hace falta) en el JSON del proceso.
bool ControladorMMU::escribirEstadoEjecucion(
    const string& carpetaEjecucion, int pid,
    const string& estado, const string& descripcion) {
 
    fs::path ruta = buscarArchivoEjecucion(carpetaEjecucion, pid);
 
    if (ruta.empty()) {
        cout << "Aviso: no se encontro el archivo de Ejecucion del PID "
             << pid << ".\n";
        return false;
    }
 
    string texto = leerArchivoCompleto(ruta);
 
    regex reEstado("\"status\"\\s*:\\s*\"[^\"]*\"");
    regex reDescripcion("\"statusDescription\"\\s*:\\s*\"[^\"]*\"");
 
    if (!regex_search(texto, reEstado)) {
        cout << "Aviso: el JSON del PID " << pid
             << " no tiene campo status.\n";
        return false;
    }
 
    bool tieneDescripcion = regex_search(texto, reDescripcion);
 
    string nuevoEstado = "\"status\": \"" + estado + "\"";
 
    // Si aun no existe statusDescription y hay algo que escribir, se agrega.
    if (!tieneDescripcion && !descripcion.empty()) {
        nuevoEstado += ",\n    \"statusDescription\": \"" + descripcion + "\"";
    }
 
    texto = regex_replace(texto, reEstado, nuevoEstado);
 
    if (tieneDescripcion) {
        texto = regex_replace(texto, reDescripcion,
            "\"statusDescription\": \"" + descripcion + "\"");
    }
 
    ofstream salida(ruta, ios::trunc);
 
    if (!salida) {
        return false;
    }
 
    salida << texto;
    return true;
}
 
// ======================================================================
//  Estado de los procesos
// ======================================================================
 
void ControladorMMU::actualizarEstado(
    int pid, const string& estado, const string& descripcion) {
 
    for (auto& solicitud : solicitudes) {
        if (solicitud.pid == pid) {
            solicitud.estado = estado;
            solicitud.descripcion = descripcion;
            return;
        }
    }
}
 
// Pasos 11 y 13 del flujo.
void ControladorMMU::verificarEstadoProcesos(
    const string& carpetaEjecucion) {

    for (auto& solicitud : solicitudes) {

        // Solo revisamos procesos que tienen memoria asignada.
        if (gestor.buscarTabla(solicitud.pid) == nullptr) {
            continue;
        }

        string estadoEjecucion;
        int ticks;

        if (!leerEjecucion(
                carpetaEjecucion,
                solicitud.pid,
                estadoEjecucion,
                ticks)) {

            cout << "Aviso: no se pudo leer la Ejecucion del PID "
                 << solicitud.pid << ".\n";

            continue;
        }

        solicitud.ticksRestantes = ticks;

        if (estadoEjecucion == EstadoProceso::TERMINATED) {

            // Liberar inmediatamente los recursos.
            liberarProceso(
                solicitud.pid,
                EstadoProceso::TERMINATED
            );

        } else if (ticks == 0) {

            // Si agotó sus ticks sin estar Terminated, pasa a Zombie.
            escribirEstadoEjecucion(
                carpetaEjecucion,
                solicitud.pid,
                EstadoProceso::ZOMBIE,
                "Ticks exhausted"
            );

            liberarProceso(
                solicitud.pid,
                EstadoProceso::ZOMBIE
            );

        } else {

            solicitud.estado = estadoEjecucion;
        }
    }
}
 
void ControladorMMU::mostrarEstadoProcesos() const {
    cout << "\n=== ESTADO DE LOS PROCESOS ===\n";
 
    for (const auto& solicitud : solicitudes) {
        cout << "PID: " << solicitud.pid
             << " | Memoria: " << solicitud.memoriaMB << " MB"
             << " | Estado: " << solicitud.estado;
 
        if (!solicitud.descripcion.empty()) {
            cout << " (" << solicitud.descripcion << ")";
        }
 
        if (solicitud.ticksRestantes >= 0) {
            cout << " | Ticks restantes: " << solicitud.ticksRestantes;
        }
 
        cout << "\n";
    }
}
 
// ======================================================================
//  Un tick completo de la MMU
// ======================================================================
 
void ControladorMMU::ejecutarCicloMMU(
    const string& carpetaAsignacion, const string& carpetaEjecucion) {
 
    cout << "\n========== CICLO MMU ==========\n";
 
    // Pasos 11 y 13: revisar procesos con memoria (Zombie / Terminated).
    verificarEstadoProcesos(carpetaEjecucion);
 
    // Paso 6: leer solicitudes nuevas de la carpeta Asignacion.
    leerAsignaciones(carpetaAsignacion);
 
    // Pasos 6, 7 y 12: asignar a los nuevos y reintentar a los Waiting.
    for (auto& solicitud : solicitudes) {
        if (solicitud.estado != EstadoProceso::NEW &&
            solicitud.estado != EstadoProceso::WAITING) {
            continue;
        }
 
        cout << "\nProcesando PID " << solicitud.pid << "...\n";
 
        if (procesarSolicitud(solicitud.pid, solicitud.memoriaMB)) {
            // Paso 7: escribir Ready en Ejecucion.
            actualizarEstado(solicitud.pid, EstadoProceso::READY);
            escribirEstadoEjecucion(carpetaEjecucion, solicitud.pid,
                                    EstadoProceso::READY, "");
            cout << "Memoria asignada correctamente.\n";
        } else {
            // Paso 6: sin memoria -> Waiting / Memory Pending.
            actualizarEstado(solicitud.pid, EstadoProceso::WAITING,
                             EstadoProceso::MEMORY_PENDING);
            escribirEstadoEjecucion(carpetaEjecucion, solicitud.pid,
                                    EstadoProceso::WAITING,
                                    EstadoProceso::MEMORY_PENDING);
            cout << "Memoria insuficiente: Waiting (Memory Pending).\n";
        }
 
        // Paso 6: la MMU borra el archivo de la carpeta Asignacion.
        if (!solicitud.rutaArchivo.empty()) {
            error_code ec;
            fs::remove(solicitud.rutaArchivo, ec);
            solicitud.rutaArchivo.clear();
        }
    }
 
    mostrarEstadoProcesos();
 
    cout << "\n========== FIN DEL CICLO ==========\n";
}

