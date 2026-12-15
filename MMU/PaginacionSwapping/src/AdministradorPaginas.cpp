#include "AdministradorPaginas.h"

AdministradorPaginas::AdministradorPaginas(
    GestorTablasPaginas& gestorTablas
) : gestor(gestorTablas) {
}

// ASIGNAR MARCO
bool AdministradorPaginas::asignarMarco(
    int pid, int numeroPagina, int numeroMarco
) {
    if (numeroMarco < 0) {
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

    if (pagina.ubicacion != ubicacionPagina::SIN_ASIGNAR) {
        return false;
    }

    if (!fifo.registrarEntrada(pid, numeroPagina)) {
        return false;
    }

    pagina.numeroMarco = numeroMarco;
    pagina.bloqueSwap = -1;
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

    if (pagina.ubicacion != ubicacionPagina::RAM ||
        pagina.numeroMarco < 0) {
        return false;
    }

    if (!fifo.eliminarPagina(pid, numeroPagina)) {
        return false;
    }

    pagina.numeroMarco = -1;
    pagina.bloqueSwap = bloqueSwap;
    pagina.ubicacion = ubicacionPagina::SWAP;

    return true;
}

// RECUPERAR PAGINA DE SWAP
bool AdministradorPaginas::recuperarDeSwap(
    int pid, int numeroPagina, int numeroMarco
) {
    if (numeroMarco < 0) {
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

    if (pagina.ubicacion != ubicacionPagina::SWAP) {
        return false;
    }

    if (!fifo.registrarEntrada(pid, numeroPagina)) {
        return false;
    }

    pagina.numeroMarco = numeroMarco;
    pagina.bloqueSwap = -1;
    pagina.ubicacion = ubicacionPagina::RAM;

    return true;
}

// LIBERAR PAGINA
bool AdministradorPaginas::liberarPagina(
    int pid, int numeroPagina
) {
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
        if (!fifo.eliminarPagina(pid, numeroPagina)) {
            return false;
        }
    }

    pagina.numeroMarco = -1;
    pagina.bloqueSwap = -1;
    pagina.ubicacion = ubicacionPagina::SIN_ASIGNAR;

    return true;
}

// CONSULTAR VICTIMA FIFO
bool AdministradorPaginas::consultarVictimaFIFO(
    ReferenciaPagina& victima
) {
    return fifo.consultarVictima(victima);
}

// MOSTRAR FIFO
void AdministradorPaginas::mostrarFIFO() {
    fifo.mostrarCola();
}