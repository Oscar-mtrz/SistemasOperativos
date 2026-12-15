#include "ReemplazoFIFO.h"
#include <iostream>
#include <queue>
using namespace std;

bool ReemplazoFIFO::registrarEntrada(int pid, int numeroPagina){
    if(pid<0 || numeroPagina<0){
        return false;
    }
    if(estaEnCola(pid, numeroPagina)){
        return false;
    }
    ReferenciaPagina nueva;
    nueva.pid=pid;
    nueva.numeroPagina=numeroPagina;
    cola.push(nueva);
    return true;
}


bool ReemplazoFIFO::obtenerVictima(ReferenciaPagina& victima){
    if(cola.empty()){
        return false;
    }
    victima = cola.front();
    cola.pop();
    return true;
}

bool ReemplazoFIFO::eliminarPagina(int pid, int numeroPagina){
    queue<ReferenciaPagina> auxiliar;
    bool encontrada = false;
    while(!cola.empty()){
        ReferenciaPagina actual=cola.front();
        cola.pop();
        if(actual.pid==pid && actual.numeroPagina==numeroPagina && !encontrada){
            encontrada = true;
        }else{
            auxiliar.push(actual);
        }
    }
    cola=auxiliar;
    return encontrada;
}

bool ReemplazoFIFO::estaEnCola(int pid, int numeroPagina){
    queue<ReferenciaPagina> auxiliar;
    bool encontrada = false;
    while(!cola.empty()){
        ReferenciaPagina actual=cola.front();
        cola.pop();
        if (actual.pid==pid && actual.numeroPagina==numeroPagina){
            encontrada=true;
        }
        auxiliar.push(actual);
    }
    cola=auxiliar;
    return encontrada;
}

void ReemplazoFIFO::mostrarCola(){
    queue<ReferenciaPagina> auxiliar=cola;
    cout << "\nOrden FIFO de paginas:\n";
    if(auxiliar.empty()){
        cout << "La cola esta vacia.\n";
        return;
    }
    while(!auxiliar.empty()){
        ReferenciaPagina actual=auxiliar.front();
        cout << "[PID: " << actual.pid << " | Pagina: " << actual.numeroPagina << "]\n";
        auxiliar.pop();
    }
}

bool ReemplazoFIFO::consultarVictima(ReferenciaPagina& victima){
    if(cola.empty()){
        return false;
    }
    victima = cola.front();
    return true;
}