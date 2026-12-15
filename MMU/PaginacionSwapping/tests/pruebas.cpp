#include "TablaPaginas.h"
#include "ReemplazoFIFO.h"
#include <iostream>
using namespace std;

int main(){
    GestorTablasPaginas gestor;
    cout << "=== PRUEBAS DE TABLAS DE PAGINAS ===\n";
    cout << "\n1. Creando proceso PID 101...\n";
    if (gestor.crearTabla(101, 150)) {
        cout << "Tabla creada correctamente.\n";
    }
    cout << "\n2. Consultando tabla...\n";
    gestor.mostrarTabla(101);
    cout << "\n3. Intentando duplicar PID...\n";
    if (!gestor.crearTabla(101, 100)) {
        cout << "Correctamente: no se permitio duplicar PID.\n";
    }
    cout << "\n4. Eliminando proceso...\n";
    if (gestor.eliminarTabla(101)) {
        cout << "Tabla eliminada correctamente.\n";
    }
    cout << "\n5. Buscando proceso eliminado...\n";
    if (gestor.buscarTabla(101) == nullptr) {
        cout << "Correctamente: el proceso ya no existe.\n";
    }

    cout << "\n========== PRUEBA FIFO ==========\n";
    ReemplazoFIFO fifo;
    fifo.registrarEntrada(101, 0);
    fifo.registrarEntrada(101, 1);
    fifo.registrarEntrada(102, 0);
    fifo.registrarEntrada(103, 0);
    fifo.mostrarCola();
    cout << "\nIntentando registrar pagina duplicada:\n";
    if (!fifo.registrarEntrada(101, 0)) {
        cout << "No se permitio el registro duplicado.\n";
    }
    ReferenciaPagina victima;
    if (fifo.obtenerVictima(victima)) {
        cout << "\nPagina seleccionada para reemplazo:\n";
        cout << "PID: " << victima.pid<< " | Pagina: " << victima.numeroPagina << "\n";
    }
    cout << "\nCola despues del reemplazo:\n";
    fifo.mostrarCola();
    return 0;
}