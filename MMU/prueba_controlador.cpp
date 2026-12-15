
#include "ControladorMMU.h"
#include <iostream>
using namespace std;

int main(){
    GestorTablasPaginas gestor;
    AdministradorPaginas administrador(gestor);
    ControladorMMU mmu(gestor,administrador);

    cout<<"=== PRUEBA DEL CICLO MMU ===\n";

    mmu.ejecutarCicloMMU("MMU/Asignacion");

    cout<<"\n=== PRUEBA FINALIZADA ===\n";
    return 0;
}
