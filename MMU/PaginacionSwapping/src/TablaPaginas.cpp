#include "include/TablasPaginas.h"
#include <iostream>
#include <algorithm>
using namespace std;

bool GestorTablasPaginas::crearTabla(int pid, int memoriaMB) {
    if(pid<0 || memoriaMB<=0){
        return false;
    }
    if(buscarTabla(pid)!=nullptr){
        return false;
    }
    TablaPaginas nuevaTabla;
    nuevaTabla.pid=pid;
    int cantidadPaginas=(memoriaMB+tamanio_pagina_MB-1)/tamanio_pagina_MB;
    for(int i=0; i<cantidadPaginas; i++){
        Pagina nuevaPagina;
        nuevaPagina.numeroPag=i;
        nuevaPagina.pid=pid;
        nuevaPagina.ubicacion=ubicacionPagina::SIN_ASIGNAR;
        nuevaPagina.numeroMarco=-1;
        nuevaPagina.bloqueSwap=-1;
        int memoriaRestante=memoriaMB-(i*tamanio_pagina_MB);
        nuevaPagina.tamanioUtilizadoMB=min(memoriaRestante, tamanio_pagina_MB);
        nuevaTabla.paginas.push_back(nuevaPagina);
    }
    tablas.push_back(nuevaTabla);
    return true;
}

TablaPaginas* GestorTablasPaginas::buscarTabla(int pid){
    for(auto& tabla: tablas){
        if(tabla.pid==pid){
            return &tabla;
        }
    }
    return nullptr;
}

bool GestorTablasPaginas::eliminarTabla(int pid){
    auto it=find_if(tablas.begin(), tablas.end(), [pid](const TablaPaginas& tabla) {
            return tabla.pid==pid;
        });
    if(it==tablas.end()){
        return false;
    }
    tablas.erase(it);
    return true;
}

void GestorTablasPaginas::mostrarTabla(int pid){
    TablaPaginas* tabla=buscarTabla(pid);
    if(tabla==nullptr){
        cout << "No existe la tabla del proceso.\n";
        return;
    }
    cout << "\nTabla de paginas del PID: " << pid << "\n";
    cout << "--------------------------------\n";
    for(const auto& pagina: tabla->paginas){
        cout << "Pagina: " << pagina.numeroPag << " | Tamano: " << pagina.tamanioUtilizadoMB << " MB" << " | Marco: " << pagina.numeroMarco << " | Ubicacion: ";
        switch(pagina.ubicacion){
            case ubicacionPagina::SIN_ASIGNAR:
                cout << "Sin asignar";
                break;

            case ubicacionPagina::RAM:
                cout << "RAM";
                break;

            case ubicacionPagina::SWAP:
                cout << "SWAP";
                break;
        }
        cout << "\n";
    }
    cout << "--------------------------------\n";
}