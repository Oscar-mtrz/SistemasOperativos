#include "PCB.h"
#include "ControladorMMU.h"
#include <iostream>

using namespace std;

int main(){

    cout << "====================================\n";
    cout << " INTEGRACION COMPLETA DEL SISTEMA\n";
    cout << "====================================\n";

    // 1. Inicializar PCB
    AdministradorPCB pcb;

    // 2. Inicializar componentes de la MMU
    GestorTablasPaginas gestor;
    AdministradorPaginas administrador(gestor);
    MemoriaPrincipal memoria;

    ControladorMMU mmu(gestor, administrador, memoria);

    // 3. Importar aplicacion del Sistema de Archivos al PCB
    cout << "\n=== SISTEMA DE ARCHIVOS -> PCB ===\n";

    bool resultado = pcb.importarYPublicar(
        "SistemaArchivos/simfs/Ejecucion/chrome.exe.json",
        "CPU/simfs/Asignacion",
        "CPU/simfs/Ejecucion"
    );

    if (!resultado){
        cout << "Error al importar la aplicacion.\n";
        return 1;
    }

    pcb.mostrarProcesos();

    // 4. La MMU recibe la solicitud y asigna memoria
    cout << "\n=== PCB -> MMU ===\n";

    mmu.ejecutarCicloMMU(
        "CPU/simfs/Asignacion",
        "CPU/simfs/Ejecucion"
    );

    // 5. Consultar memoria fisica
    cout << "\n=== ESTADO DE LA MEMORIA RAM ===\n";

    memoria.consultarMemoria();

    cout << "\nMarcos libres: "
         << memoria.obtenerMarcosLibres() << "\n";

    cout << "\n====================================\n";
    cout << " FIN DE LA PRUEBA DE INTEGRACION\n";
    cout << "====================================\n";

    return 0;
}