#include "AdministradorPaginas.h"

// CONSTRUCTOR
AdministradorPaginas::AdministradorPaginas(
    GestorTablasPaginas& gestorTablas,
    MemoriaPrincipal& memoriaPrincipal
) : gestor(gestorTablas), memoria(memoriaPrincipal) {
}

// ASIGNAR MARCO
bool AdministradorPaginas::asignarMarco(int pid, int numeroPagina) {
    TablaPaginas* tabla = gestor.buscarTabla(pid);

    if (tabla == nullptr) {
        return false;
    }

    if (numeroPagina < 0 ||
        numeroPagina >= static_cast<int>(tabla->paginas.size())) {
        return false;
    }

    Pagina& pagina = tabla->paginas[numeroPagina];

    if (pagina.ubicacion != ubicacionPagina::SIN_ASIGNAR) {
        return false;
    }

    int numeroMarco;

    if (!memoria.asignarMarcos(pid, numeroPagina, numeroMarco)) {
        return false;
    }

    pagina.numeroMarco = numeroMarco;
    pagina.ubicacion = ubicacionPagina::RAM;

    return true;
}

// ENVIAR PAGINA A SWAP
bool AdministradorPaginas::enviarASwap(
    int pid, int numeroPagina, int bloqueSwap
) {
    if (bloqueSwap < 0) {
        return false;
    }

    TablaPaginas* tabla = gestor.buscarTabla(pid);

    if (tabla == nullptr) {
        return false;
    }

    if (numeroPagina < 0 ||
        numeroPagina >= static_cast<int>(tabla->paginas.size())) {
        return false;
    }

    Pagina& pagina = tabla->paginas[numeroPagina];

    if (pagina.ubicacion != ubicacionPagina::RAM) {
        return false;
    }

    if (!memoria.liberarMarcos(pid, numeroPagina)) {
        return false;
    }

    pagina.numeroMarco = -1;
    pagina.bloqueSwap = bloqueSwap;
    pagina.ubicacion = ubicacionPagina::SWAP;

    return true;
}

// RECUPERAR PAGINA DE SWAP
bool AdministradorPaginas::recuperarDeSwap(int pid, int numeroPagina) {
    TablaPaginas* tabla = gestor.buscarTabla(pid);

    if (tabla == nullptr) {
        return false;
    }

    if (numeroPagina < 0 ||
        numeroPagina >= static_cast<int>(tabla->paginas.size())) {
        return false;
    }

    Pagina& pagina = tabla->paginas[numeroPagina];

    if (pagina.ubicacion != ubicacionPagina::SWAP) {
        return false;
    }

    int numeroMarco;

    if (!memoria.asignarMarcos(pid, numeroPagina, numeroMarco)) {
        return false;
    }

    pagina.numeroMarco = numeroMarco;
    pagina.bloqueSwap = -1;
    pagina.ubicacion = ubicacionPagina::RAM;

    return true;
}

// LIBERAR PAGINA
bool AdministradorPaginas::liberarPagina(int pid, int numeroPagina) {
    TablaPaginas* tabla = gestor.buscarTabla(pid);

    if (tabla == nullptr) {
        return false;
    }

    if (numeroPagina < 0 ||
        numeroPagina >= static_cast<int>(tabla->paginas.size())) {
        return false;
    }

    Pagina& pagina = tabla->paginas[numeroPagina];

    if (pagina.ubicacion == ubicacionPagina::RAM) {
        if (!memoria.liberarMarcos(pid, numeroPagina)) {
            return false;
        }
    }

    pagina.numeroMarco = -1;
    pagina.bloqueSwap = -1;
    pagina.ubicacion = ubicacionPagina::SIN_ASIGNAR;

    return true;
}