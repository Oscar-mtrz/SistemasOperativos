#include "ControladorMMU.h"
#include <iostream>
#include <fstream>

using namespace std;

int main(){

    GestorTablasPaginas gestor;
    AdministradorPaginas administrador(gestor);
    MemoriaPrincipal memoria;

    ControladorMMU mmu(gestor, administrador, memoria);

    cout << "=== PRUEBA DE INTEGRACION PCB - MMU ===\n";

    // PRIMER CICLO: asignar memoria
    mmu.ejecutarCicloMMU(
        "CPU/simfs/Asignacion",
        "CPU/simfs/Ejecucion"
    );

    cout << "\n=== MEMORIA DESPUES DE ASIGNAR ===\n";
    memoria.consultarMemoria();

    cout << "\nMarcos libres: "
         << memoria.obtenerMarcosLibres() << "\n";

    // SIMULAR LA TERMINACION DEL PROCESO
    ofstream archivo("CPU/simfs/Ejecucion/2.json", ios::trunc);

    archivo << "{\n"
            << "    \"pid\": 2,\n"
            << "    \"name\": \"Calculadora\",\n"
            << "    \"requiredMemoryMB\": 10,\n"
            << "    \"priority\": 2,\n"
            << "    \"ticksRemaining\": 15,\n"
            << "    \"status\": \"Terminated\"\n"
            << "}\n";

    archivo.close();

    cout << "\n=== PROCESO PID 2 TERMINADO ===\n";

    // SEGUNDO CICLO: detectar terminacion y liberar memoria
    mmu.ejecutarCicloMMU(
        "CPU/simfs/Asignacion",
        "CPU/simfs/Ejecucion"
    );

    cout << "\n=== MEMORIA DESPUES DE LIBERAR ===\n";

    memoria.consultarMemoria();

    cout << "\nMarcos libres: "
         << memoria.obtenerMarcosLibres() << "\n";

    cout << "\n=== PRUEBA FINALIZADA ===\n";

    return 0;
}