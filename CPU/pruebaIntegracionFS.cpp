#include "PCB.h"
#include <iostream>

int main(){

    AdministradorPCB pcb;

    std::cout << "=== INTEGRACION SISTEMA DE ARCHIVOS - PCB ===\n";

    bool resultado = pcb.importarYPublicar(
        "SistemaArchivos/simfs/Ejecucion/chrome.exe.json",
        "CPU/simfs/Asignacion",
        "CPU/simfs/Ejecucion"
    );

    if (resultado){
        std::cout << "\nAplicacion integrada correctamente.\n";
    }
    else{
        std::cout << "\nNo se pudo integrar la aplicacion.\n";
    }

    pcb.mostrarProcesos();

    return 0;
}