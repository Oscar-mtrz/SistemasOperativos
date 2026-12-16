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
    void ejecutarProcesosCPU();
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

void CoordinadorSistema::actualizarColaFIFO(){
    cout << "\n====================================\n";
    cout << " ACTUALIZANDO COLA FIFO\n";
    cout << "====================================\n";
    const auto& listaProcesos = pcb.obtenerProcesos();
    for(const Proceso& proceso : listaProcesos){
        string rutaJSON = "CPU/simfs/Ejecucion/"+ to_string(proceso.PID) + ".json";
        if (!fs::exists(rutaJSON))
            continue;
        ifstream archivo(rutaJSON);
        if (!archivo.is_open())
            continue;
        json datos;
        try{
            archivo >> datos;
        }
        catch(const json::parse_error&){
            cout << "Error al leer el JSON del PID " << proceso.PID << "\n";
            continue;
        }
        archivo.close();
        if (!datos.contains("status"))
            continue;
        string estadoMMU = datos["status"];
        if (estadoMMU == "Ready"){
            pcb.cambiarEstado(proceso.PID, Estado::READY);
            if(!planificador.contiene(proceso.PID)){
                planificador.encolar(proceso.PID);
                cout << "PID " << proceso.PID << " (" << proceso.nombre << ") agregado a FIFO.\n";
            }
        }
    }
    cout << "\nCola FIFO actual:\n";
    planificador.mostrarCola();
}

void CoordinadorSistema::ejecutarProcesosCPU()
{
    cout << "\n====================================\n";
    cout << " INICIANDO EJECUCION DE CPU\n";
    cout << "====================================\n";

    cpu.ejecutarCiclo();

    cout << "\nEstado final de la CPU:\n";
    cpu.mostrarEstado();
}