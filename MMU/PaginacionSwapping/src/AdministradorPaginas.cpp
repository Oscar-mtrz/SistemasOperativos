#include "AdministradorPaginas.h"

AdministradorPaginas::AdministradorPaginas(GestorTablasPaginas& gestorTablas):gestor(gestorTablas){}

bool AdministradorPaginas::asignarMarco(int pid, int numeroPagina, int numeroMarco){
    if(numeroMarco<0) return false;
    TablaPaginas* tabla = gestor.buscarTabla(pid);
    if(tabla == nullptr) return false;
    if(numeroPagina<0 || numeroPagina>=static_cast<int>(tabla->paginas.size())){
        return false;
    }
    Pagina& pagina = tabla->paginas[numeroPagina];
    if(pagina.ubicacion!=ubicacionPagina::SIN_ASIGNAR){
        return false;
    }
    if(!fifo.registrarEntrada(pid, numeroPagina)){
        return false;
    }
    pagina.numeroMarco=numeroMarco;
    pagina.bloqueSwap=-1;
    pagina.ubicacion=ubicacionPagina::RAM;
    return true;
}

bool AdministradorPaginas::enviarASwap(int pid, int numeroPagina, int bloqueSwap){
    if (bloqueSwap < 0) return false;
    TablaPaginas* tabla = gestor.buscarTabla(pid);
    if (tabla == nullptr) return false;
    if (numeroPagina < 0 || numeroPagina >= static_cast<int>(tabla->paginas.size())){
        return false;
    }
    Pagina& pagina = tabla->paginas[numeroPagina];
    if(pagina.ubicacion!=ubicacionPagina::RAM){
        return false;
    }

    if(!fifo.eliminarPagina(pid, numeroPagina)){
        return false;
    }
    pagina.numeroMarco=-1;
    pagina.bloqueSwap=bloqueSwap;
    pagina.ubicacion=ubicacionPagina::SWAP;
    return true;
}

bool AdministradorPaginas::recuperarDeSwap(int pid, int numeroPagina, int numeroMarco){
    if(numeroMarco<0) return false;
    TablaPaginas* tabla=gestor.buscarTabla(pid);
    if (tabla == nullptr) return false;
    if(numeroPagina<0 || numeroPagina>=static_cast<int>(tabla->paginas.size())){
        return false;
    }
    Pagina& pagina = tabla->paginas[numeroPagina];
    if(pagina.ubicacion!=ubicacionPagina::SWAP){
        return false;
    }
    if(!fifo.registrarEntrada(pid, numeroPagina)){
        return false;
    }
    pagina.numeroMarco = numeroMarco;
    pagina.bloqueSwap = -1;
    pagina.ubicacion = ubicacionPagina::RAM;
    return true;
}

bool AdministradorPaginas::liberarPagina(int pid, int numeroPagina){
    TablaPaginas* tabla = gestor.buscarTabla(pid);
    if (tabla == nullptr) return false;
    if(numeroPagina<0 || numeroPagina>=static_cast<int>(tabla->paginas.size())){
        return false;
    }
    Pagina& pagina = tabla->paginas[numeroPagina];
    if(pagina.ubicacion==ubicacionPagina::RAM){
        if(!fifo.eliminarPagina(pid, numeroPagina)){
            return false;
        }
    }
    pagina.numeroMarco = -1;
    pagina.bloqueSwap = -1;
    pagina.ubicacion = ubicacionPagina::SIN_ASIGNAR;
    return true;
}

bool AdministradorPaginas::consultarVictimaFIFO(ReferenciaPagina& victima){
    return fifo.consultarVictima(victima);
}

void AdministradorPaginas::mostrarFIFO() {
    fifo.mostrarCola();
}