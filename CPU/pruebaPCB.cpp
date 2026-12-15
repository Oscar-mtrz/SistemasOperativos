#include "PCB.h"
#include <iostream>

int main(){

    AdministradorPCB pcb;

    int PID = pcb.crearProceso(
        "Calculadora",
        10,
        15,
        2
    );

    if (PID == -1){
        std::cout << "No se pudo crear el proceso.\n";
        return 1;
    }

    bool resultado = pcb.publicarProceso(
        PID,
        "simfs/Asignacion",
        "simfs/Ejecucion"
    );

    if (resultado){
        std::cout << "\nPrueba completada correctamente.\n";
    } else {
        std::cout << "\nError al publicar el proceso.\n";
    }

    pcb.mostrarProcesos();

    return 0;
}