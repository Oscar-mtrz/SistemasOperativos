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
};

CoordinadorSistema::CoordinadorSistema():cpu(pcb, planificador), administrador(gestor), mmu(gestor, administrador, memoria){
    cout << "====================================\n";
    cout << " SISTEMA OPERATIVO INICIALIZADO\n";
    cout << "====================================\n";
}