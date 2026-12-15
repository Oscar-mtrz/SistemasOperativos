#include "TablaPaginas.h"
#include "ReemplazoFIFO.h"
#include <iostream>
#include "AdministradorPaginas.h"
using namespace std;

int main(){
    cout << "\n========== INTEGRACION FIFO Y ADMINISTRADOR ==========\n";
    GestorTablasPaginas gestor;
    gestor.crearTabla(201, 192);
    AdministradorPaginas administrador(gestor);
    administrador.asignarMarco(201, 0, 0);
    administrador.asignarMarco(201, 1, 1);
    administrador.asignarMarco(201, 2, 2);
    cout << "\nCola FIFO inicial:\n";
    administrador.mostrarFIFO();
    ReferenciaPagina victima;
    if(administrador.consultarVictimaFIFO(victima)){
        cout << "\nProxima pagina para reemplazo:\n";
        cout << "PID: " << victima.pid << " | Pagina: " << victima.numeroPagina << "\n";
    }
    administrador.enviarASwap(201, 0, 10);
    cout << "\nCola FIFO despues del intercambio:\n";
    administrador.mostrarFIFO();
    administrador.recuperarDeSwap(201, 0, 3);
    cout << "\nCola FIFO despues de recuperar la pagina:\n";
    administrador.mostrarFIFO();
    gestor.mostrarTabla(201);
    return 0;
}