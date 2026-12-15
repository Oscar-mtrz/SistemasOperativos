#include "ControladorMMU.h"
#include <iostream>
using namespace std;

int main(){
    GestorTablasPaginas gestor;
    AdministradorPaginas administrador(gestor);
    MemoriaPrincipal memoria;

    ControladorMMU mmu(gestor, administrador, memoria);

    cout<<"=== PRUEBA DE SWAPPING ===\n";

    cout<<"\nCreando proceso 201...\n";
    cout<<mmu.procesarSolicitud(201,1088)<<endl;

    TablaPaginas* tabla=gestor.buscarTabla(201);

    if(tabla==nullptr){
        cout<<"No se encontro el proceso.\n";
        return 1;
    }

    cout<<"\n=== PAGINAS DESPUES DEL REEMPLAZO ===\n";

    for(const auto& pagina:tabla->paginas){
        cout<<"Pagina "<<pagina.numeroPag
            <<" | Ubicacion: ";

        if(pagina.ubicacion==ubicacionPagina::RAM)
            cout<<"RAM";
        else if(pagina.ubicacion==ubicacionPagina::SWAP)
            cout<<"SWAP";
        else
            cout<<"SIN ASIGNAR";

        cout<<endl;
    }

    cout<<"\nIntentando recuperar pagina 0...\n";

    if(mmu.recuperarPagina(201,0))
        cout<<"Pagina recuperada correctamente.\n";
    else
        cout<<"No se pudo recuperar la pagina.\n";

    cout<<"\n=== ESTADO FINAL ===\n";

    tabla=gestor.buscarTabla(201);

    for(const auto& pagina:tabla->paginas){
        cout<<"Pagina "<<pagina.numeroPag
            <<" | Ubicacion: ";

        if(pagina.ubicacion==ubicacionPagina::RAM)
            cout<<"RAM";
        else if(pagina.ubicacion==ubicacionPagina::SWAP)
            cout<<"SWAP";
        else
            cout<<"SIN ASIGNAR";

        cout<<endl;
    }

    cout<<"\n=== LIBERANDO PROCESO ===\n";

    mmu.liberarProceso(201);

    // COMPROBAR ELIMINACION DE LA TABLA
    if(gestor.buscarTabla(201)==nullptr)
        cout<<"[OK] Tabla del proceso eliminada.\n";
    else
        cout<<"[ERROR] La tabla sigue existiendo.\n";

    // COMPROBAR MARCOS LIBRES
    cout<<"Marcos libres: "
         <<memoria.obtenerMarcosLibres()
        <<" de 16\n";

    if(memoria.obtenerMarcosLibres()==16)
        cout<<"[OK] Toda la RAM fue liberada.\n";
    else
        cout<<"[ERROR] Quedan marcos ocupados.\n";

    // COMPROBAR BLOQUES SWAP LIBRES
    cout<<"Bloques SWAP libres: "
         <<mmu.obtenerBloquesSwapLibres()
         <<" de 64\n";

    if(mmu.obtenerBloquesSwapLibres()==64)
         cout<<"[OK] Todo el espacio SWAP fue liberado.\n";
    else
        cout<<"[ERROR] Quedan bloques SWAP ocupados.\n";

    return 0;
}

