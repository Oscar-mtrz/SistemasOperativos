#include "ControladorMMU.h"
#include <iostream>

using namespace std;

int main(){

    GestorTablasPaginas gestor;
    AdministradorPaginas administrador(gestor);
    MemoriaPrincipal memoria;

    ControladorMMU mmu(gestor, administrador, memoria);

    cout << "=== PRUEBA DE INTEGRACION PCB - MMU ===\n";

    mmu.ejecutarCicloMMU(
        "CPU/simfs/Asignacion",
        "CPU/simfs/Ejecucion"
    );

    cout << "\n=== ESTADO FINAL DE LA MMU ===\n";

    mmu.mostrarEstadoProcesos();

    cout << "\n=== PRUEBA FINALIZADA ===\n";

    return 0;
}