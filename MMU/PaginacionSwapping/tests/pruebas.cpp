#include "TablaPaginas.h"
#include <iostream>

using namespace std;

int main() {

    GestorTablasPaginas gestor;

    cout << "=== PRUEBAS DE TABLAS DE PAGINAS ===\n";

    // Crear proceso
    cout << "\n1. Creando proceso PID 101...\n";

    if (gestor.crearTabla(101, 150)) {
        cout << "Tabla creada correctamente.\n";
    }

    // Mostrar tabla
    cout << "\n2. Consultando tabla...\n";

    gestor.mostrarTabla(101);

    // Intentar duplicar PID
    cout << "\n3. Intentando duplicar PID...\n";

    if (!gestor.crearTabla(101, 100)) {
        cout << "Correctamente: no se permitio duplicar PID.\n";
    }

    // Eliminar tabla
    cout << "\n4. Eliminando proceso...\n";

    if (gestor.eliminarTabla(101)) {
        cout << "Tabla eliminada correctamente.\n";
    }

    // Buscar proceso eliminado
    cout << "\n5. Buscando proceso eliminado...\n";

    if (gestor.buscarTabla(101) == nullptr) {
        cout << "Correctamente: el proceso ya no existe.\n";
    }

    return 0;
}