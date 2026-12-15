#include "PCB.h"
#include <iostream>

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