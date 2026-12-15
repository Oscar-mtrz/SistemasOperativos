#include "MemoriaPrincipal.h"
#include <iostream>

using namespace std;

// CONSTRUCTOR
MemoriaPrincipal::MemoriaPrincipal(int ramMB, int paginaMB) {
    tamanioRAM = ramMB;
    tamanioPagina = paginaMB;

    if (tamanioRAM <= 0 || tamanioPagina <= 0) {
        cantidadMarcos = 0;
    } else {
        cantidadMarcos = tamanioRAM / tamanioPagina;
    }

    inicializarMemoria();
}

// INICIALIZAR MEMORIA
void MemoriaPrincipal::inicializarMemoria() {
    marcos.clear();

    for (int i = 0; i < cantidadMarcos; i++) {
        Marco nuevoMarco;

        nuevoMarco.numeroMarco = i;
        nuevoMarco.pidPropietario = -1;
        nuevoMarco.paginaAsociada = -1;
        nuevoMarco.ocupado = false;

        marcos.push_back(nuevoMarco);
    }
}

// ASIGNAR MARCO A UNA PAGINA
bool MemoriaPrincipal::asignarMarcos(int pid, int numeroPagina, int& numeroMarco) {
    if (pid < 0 || numeroPagina < 0) {
        return false;
    }

    for (int i = 0; i < cantidadMarcos; i++) {
        if (!marcos[i].ocupado) {
            marcos[i].pidPropietario = pid;
            marcos[i].paginaAsociada = numeroPagina;
            marcos[i].ocupado = true;

            numeroMarco = marcos[i].numeroMarco;

            return true;
        }
    }

    return false;
}

// LIBERAR MARCO
bool MemoriaPrincipal::liberarMarcos(int pid, int numeroPagina) {
    for (int i = 0; i < cantidadMarcos; i++) {
        if (marcos[i].ocupado &&
            marcos[i].pidPropietario == pid &&
            marcos[i].paginaAsociada == numeroPagina) {

            marcos[i].pidPropietario = -1;
            marcos[i].paginaAsociada = -1;
            marcos[i].ocupado = false;

            return true;
        }
    }

    return false;
}

// OBTENER CANTIDAD DE MARCOS LIBRES
int MemoriaPrincipal::obtenerMarcosLibres() const {
    int libres = 0;

    for (const auto& marco : marcos) {
        if (!marco.ocupado) {
            libres++;
        }
    }

    return libres;
}

// CONSULTAR ESTADO DE LA MEMORIA
void MemoriaPrincipal::consultarMemoria() const {
    cout << "\n====== MEMORIA PRINCIPAL ======\n";
    cout << "RAM: " << tamanioRAM << " MB\n";
    cout << "Tamano de pagina: " << tamanioPagina << " MB\n";
    cout << "Total de marcos: " << cantidadMarcos << "\n";
    cout << "Marcos libres: " << obtenerMarcosLibres() << "\n\n";

    for (const auto& marco : marcos) {
        cout << "Marco " << marco.numeroMarco << " | ";

        if (marco.ocupado) {
            cout << "Ocupado | PID: " << marco.pidPropietario
                 << " | Pagina: " << marco.paginaAsociada;
        } else {
            cout << "Libre";
        }

        cout << "\n";
    }

    cout << "===============================\n";
}