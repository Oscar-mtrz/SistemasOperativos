#include "PCB.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <nlohmann/json.hpp>
std::string estadoATexto(Estado estado);

AdministradorPCB::AdministradorPCB(){
    siguientePID = 2;

    Proceso systemd;

    systemd.PID = 1;
    systemd.PPID = 0;
    systemd.nombre = "systemd";
    systemd.prioridad = 0;
    systemd.memoriaMB = 1;
    systemd.ticksRestantes = 0;
    systemd.estado = Estado::RUNNING;

    procesos.push_back(systemd);
}

int AdministradorPCB::crearProceso(
    std::string nombre,
    int memoria,
    int ticks,
    int prioridad
){
    if (existeProcesoActivo(nombre)){
        std::cout << "El programa ya tiene un proceso activo!\n";
        return -1;
    }

    Proceso nuevo;

    nuevo.PID = siguientePID++;
    nuevo.PPID = 1;

    nuevo.nombre = nombre;
    nuevo.memoriaMB = memoria;
    nuevo.ticksRestantes = ticks;
    nuevo.prioridad = prioridad;

    nuevo.estado = Estado::NEW;

    procesos.push_back(nuevo);

    std::cout << "Proceso creado correctamente.\n";
    std::cout << "PID asignado: " << nuevo.PID << "\n";

    return nuevo.PID;
}

bool AdministradorPCB::solicitarMemoria(int PID, const std::string& carpeta){
    Proceso* p = buscarProceso(PID);
    if (p == nullptr) {
        std::cout << "Proceso no encontrado.\n";
        return false;
    }
    if (p->estado != Estado::NEW) {
        std::cout << "El proceso no esta en estado NEW.\n";
        return false;
    }
    std::filesystem::create_directories(carpeta);
    std::ofstream archivo(carpeta + "/solicitudes.txt",
                          std::ios::app);
    if (!archivo.is_open()) {
        std::cout << "No se pudo crear la solicitud.\n";
        return false;
    }
    archivo << p->PID << " "
            << estadoATexto(p->estado) << " "
            << p->memoriaMB << "\n";
    archivo.close();
    std::cout << "Solicitud enviada a la MMU.\n";
    return true;
}

bool AdministradorPCB::existeProcesoActivo(std::string nombre){
    for (const auto& p : procesos){
        if (p.nombre == nombre &&
            p.estado != Estado::TERMINATED){

            return true;
        }
    }

    return false;
}

void AdministradorPCB::cambiarEstado(
    int PID,
    Estado nuevoEstado
){
    Proceso* p = buscarProceso(PID);

    if (p == nullptr){
        std::cout << "PID no encontrado!\n";
        return;
    }

    if (p->estado == Estado::TERMINATED){
        std::cout << "El proceso ya termino.\n";
        return;
    }

    p->estado = nuevoEstado;
}

Proceso* AdministradorPCB::buscarProceso(int PID){
    for (auto& p : procesos){
        if (p.PID == PID){
            return &p;
        }
    }

    return nullptr;
}

std::string estadoATexto(Estado estado){
    switch (estado){
        case Estado::NEW:
            return "New";
        case Estado::READY:
            return "Ready";
        case Estado::RUNNING:
            return "Running";
        case Estado::WAITING:
            return "Waiting";
        case Estado::TERMINATED:
            return "Terminated";
        default:
            return "Unknown";
    }
}

void AdministradorPCB::mostrarProcesos(){
    std::cout << "\n";
    std::cout << "========== PROCESOS ==========\n";
    std::cout << "PID\tPPID\tNOMBRE\tPRIORIDAD\tTICKS\tSTATUS\n";

    for (const auto& p : procesos){
        std::cout
            << p.PID << "\t"
            << p.PPID << "\t"
            << p.nombre << "\t"
            << p.prioridad << "\t\t"
            << p.ticksRestantes << "\t"
            << estadoATexto(p.estado)
            << "\n";
    }

    std::cout << "==============================\n";
}

bool AdministradorPCB::finalizarProceso(int PID){
    if (PID == 1){
        std::cout << "Error: no se puede finalizar systemd!\n";
        return false;
    }

    Proceso* p = buscarProceso(PID);

    if (p == nullptr){
        std::cout << "Proceso no encontrado.\n";
        return false;
    }

    if (p->estado == Estado::TERMINATED){
        std::cout << "El proceso ya termino.\n";
        return false;
    }

    p->estado = Estado::TERMINATED;

    std::cout << "Proceso " << PID << " finalizado correctamente.\n";

    return true;
}

bool AdministradorPCB::publicarProceso(
    int PID,
    const std::string& carpetaAsignacion,
    const std::string& carpetaEjecucion
){
    Proceso* p = buscarProceso(PID);

    if (p == nullptr){
        std::cout << "Proceso no encontrado.\n";
        return false;
    }

    if (p->estado != Estado::NEW){
        std::cout << "El proceso no esta en estado NEW.\n";
        return false;
    }

    namespace fs = std::filesystem;

    fs::create_directories(carpetaAsignacion);
    fs::create_directories(carpetaEjecucion);

    // Nombre de los archivos segun el PID
    fs::path archivoAsignacion =
        fs::path(carpetaAsignacion) /
        (std::to_string(PID) + ".txt");

    fs::path archivoEjecucion =
        fs::path(carpetaEjecucion) /
        (std::to_string(PID) + ".json");

    // Crear solicitud para la MMU
    std::ofstream solicitud(archivoAsignacion);

    if (!solicitud.is_open()){
        std::cout << "No se pudo crear la solicitud.\n";
        return false;
    }

    solicitud << p->PID << " "
              << estadoATexto(p->estado) << " "
              << p->memoriaMB << "\n";

    solicitud.close();

    // Crear informacion de ejecucion del proceso
    std::ofstream ejecucion(archivoEjecucion);

    if (!ejecucion.is_open()){
        fs::remove(archivoAsignacion);
        std::cout << "No se pudo crear el archivo de ejecucion.\n";
        return false;
    }

    ejecucion << "{\n"
              << "    \"pid\": " << p->PID << ",\n"
              << "    \"name\": \"" << p->nombre << "\",\n"
              << "    \"requiredMemoryMB\": " << p->memoriaMB << ",\n"
              << "    \"priority\": " << p->prioridad << ",\n"
              << "    \"ticksRemaining\": " << p->ticksRestantes << ",\n"
              << "    \"status\": \""
              << estadoATexto(p->estado) << "\"\n"
              << "}\n";

    ejecucion.close();

    std::cout << "Proceso publicado correctamente.\n";
    std::cout << "Solicitud: " << archivoAsignacion.string() << "\n";
    std::cout << "Ejecucion: " << archivoEjecucion.string() << "\n";

    return true;
}

bool AdministradorPCB::importarYPublicar(const std::string& archivoEntrada, const std::string& carpetaAsignacion, const std::string& carpetaEjecucion){
    namespace fs = std::filesystem;
    using json = nlohmann::json;
    // Abrir JSON generado por el Sistema de Archivos
    std::ifstream archivo(archivoEntrada);
    if (!archivo.is_open()){
        std::cout << "No se pudo abrir el JSON del Sistema de Archivos.\n";
        return false;
    }
    try {
        json datos;
        archivo >> datos;
        archivo.close();
        // Obtener datos de la aplicacion
        std::string nombre = datos.at("name").get<std::string>();
        int memoria = datos.at("requiredMemoryMB").get<int>();
        int prioridad = datos.at("priority").get<int>();
        int ticks = datos.at("ticksRequired").get<int>();
        std::string estado = datos.at("status").get<std::string>();
        if (estado != "NEW"){
            std::cout << "La aplicacion no esta en estado NEW.\n";
            return false;
        }
        // Crear proceso y asignar PID
        int PID = crearProceso(nombre, memoria, ticks, prioridad);
        if (PID == -1){
            return false;
        }
        // Publicar proceso para la MMU
        if (!publicarProceso(PID, carpetaAsignacion, carpetaEjecucion)){
            return false;
        }
        std::cout << "Aplicacion importada correctamente: "
                  << nombre << "\n";
        // Renombrar el JSON para evitar importarlo otra vez
        fs::rename(
            archivoEntrada,
            archivoEntrada + ".procesado"
        );
        return true;
    }
    catch (const std::exception& e){
        std::cout << "Error al leer JSON: " << e.what() << "\n";
        return false;
    }
}

const std::vector<Proceso>& AdministradorPCB::obtenerProcesos() const{
    return procesos;
}