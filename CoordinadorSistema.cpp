#include "CPU/PCB.h"
#include "CPU/FIFO.h"
#include "CPU/CPU.h"
#include "MMU/include/ControladorMMU.h"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <nlohmann/json.hpp>

using namespace std;
namespace fs = std::filesystem;
using json = nlohmann::json;

class CoordinadorSistema{
    private:
    AdministradorPCB pcb;
    FIFO planificador;
    CPU cpu;
    GestorTablasPaginas gestor;
    AdministradorPaginas administrador;
    MemoriaPrincipal memoria;
    ControladorMMU mmu;

    public:
    CoordinadorSistema();
    bool importarSolicitudesFS();
    void procesarSolicitudesMMU();
    void actualizarColaFIFO();
};

CoordinadorSistema::CoordinadorSistema():cpu(pcb, planificador), administrador(gestor), mmu(gestor, administrador, memoria){
    cout << "====================================\n";
    cout << " SISTEMA OPERATIVO INICIALIZADO\n";
    cout << "====================================\n";
}

bool CoordinadorSistema::importarSolicitudesFS(){
    string carpetaEntrada = "SistemaArchivos/simfs/Ejecucion";
    string carpetaAsignacion = "CPU/simfs/Asignacion";
    string carpetaEjecucion = "CPU/simfs/Ejecucion";
    if(!fs::exists(carpetaEntrada)){
        cout << "No existe la carpeta de solicitudes del Sistema de Archivos.\n";
        return false;
    }
    bool seImporto = false;
    for(const auto& archivo : fs::directory_iterator(carpetaEntrada)){
        if(archivo.path().extension() == ".json"){
            cout << "\nImportando: " << archivo.path().filename().string() << "\n";
            bool resultado = pcb.importarYPublicar(
                archivo.path().string(),
                carpetaAsignacion,
                carpetaEjecucion
            );
            if(resultado){
                cout << "Proceso importado correctamente.\n";
                seImporto = true;
            }else{
                cout << "No se pudo importar el proceso.\n";
            }
        }
    }
    if(!seImporto){
        cout << "\nNo se encontraron solicitudes nuevas.\n";
    }
    return seImporto;
}

void CoordinadorSistema::procesarSolicitudesMMU(){
    cout << "\n====================================\n";
    cout << " PROCESANDO SOLICITUDES EN LA MMU\n";
    cout << "====================================\n";
    mmu.ejecutarCicloMMU("CPU/simfs/Asignacion","CPU/simfs/Ejecucion");
    cout << "\nEstado actual de la memoria RAM:\n";
    memoria.consultarMemoria();
    cout << "\nMarcos libres: " << memoria.obtenerMarcosLibres() << "\n";
}

