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
    mmu.mostrarEstadoSwap();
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

void CoordinadorSistema::ejecutarProcesosCPU(){
    cout << "\n====================================\n";
    cout << " INICIANDO EJECUCION DE CPU\n";
    cout << "====================================\n";

    while (cpu.hayProcesosPendientes()){
        cpu.ejecutarTick();
        const auto& lista = pcb.obtenerProcesos();
        for (const Proceso& proceso : lista){
            string ruta = "CPU/simfs/Ejecucion/"
                        + to_string(proceso.PID) + ".json";
            if (!fs::exists(ruta))
                continue;
            ifstream entrada(ruta);
            if (!entrada.is_open())
                continue;
            json datos;
            try{
                entrada >> datos;
            }
            catch(...){
                entrada.close();
                continue;
            }
            entrada.close();
            datos["ticksRemaining"] = proceso.ticksRestantes;
            switch (proceso.estado){
                case Estado::READY:
                    datos["status"] = "Ready";
                    break;

                case Estado::RUNNING:
                    datos["status"] = "Running";
                    break;

                case Estado::TERMINATED:
                    datos["status"] = "Terminated";
                    break;

                case Estado::WAITING:
                    datos["status"] = "Waiting";
                    break;

                default:
                    datos["status"] = "New";
                    break;
            }
            ofstream salida(ruta);
            if (salida.is_open())
                salida << datos.dump(4);
        }
        mmu.verificarEstadoProcesos("CPU/simfs/Ejecucion");
    }
    cpu.mostrarEstado();
    cout << "\nEjecucion de CPU finalizada.\n";
    cout << "\n====================================\n";
    cout << " ESTADO DE RAM DESPUES DE EJECUTAR\n";
    cout << "====================================\n";

    memoria.consultarMemoria();

    cout << "\nMarcos libres despues de finalizar: "
     << memoria.obtenerMarcosLibres() << "\n";
     mmu.mostrarEstadoSwap();
}

int main(){
    CoordinadorSistema sistema;
    cout << "\n=== ETAPA 1: SISTEMA DE ARCHIVOS -> PCB ===\n";
    bool importado = sistema.importarSolicitudesFS();
    if(!importado){
        cout << "\nNo hay procesos nuevos para ejecutar.\n";
        return 0;
    }
    cout << "\n=== ETAPA 2: PCB -> MMU ===\n";
    sistema.procesarSolicitudesMMU();
    cout << "\n=== ETAPA 3: MMU -> FIFO ===\n";
    sistema.actualizarColaFIFO();
    cout << "\n=== ETAPA 4: FIFO -> CPU ===\n";
    sistema.ejecutarProcesosCPU();
    cout << "\n====================================\n";
    cout << " SISTEMA OPERATIVO FINALIZADO\n";
    cout << "====================================\n";
    return 0;
}