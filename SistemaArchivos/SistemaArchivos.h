#ifndef SISTEMA_ARCHIVOS_H
#define SISTEMA_ARCHIVOS_H

#include <string>
#include <vector>

// ---------------- Constantes del disco simulado ----------------
const int NUM_BLOQUES   = 64;   // bloques del disco
const int TAM_BLOQUE    = 32;   // bytes de texto por bloque
const int MAX_INODOS    = 20;   // inodos disponibles
const int MB_POR_BLOQUE = 40;   // una app usa 1 bloque por cada 40 MB
const int PRIMER_INODO  = 101;  // numero del primer inodo

// ---------------- Journal ----------------
const int OP_CREAR = 0, OP_ESCRIBIR = 1, OP_ELIMINAR = 2, OP_INSTALAR = 3;

// Un bloque del disco: guarda un pedazo de texto
struct Bloque {
    bool usado = false;
    std::string datos;
};

// Un inodo: datos del archivo o de la app + lista de sus bloques
struct Inodo {
    bool usado = false;
    int numero = 0;
    std::string nombre;
    std::string ruta;
    std::string tipo = "ARCHIVO";   // "ARCHIVO" o "APP"

    // solo para apps (vienen del CSV)
    int memoriaMB = 0;
    int discoMB = 0;
    int prioridad = 0;
    int ticks = 0;
    int tickCreacion = 0;

    int tamanoBytes = 0;
    std::string permisos = "rwx";
    std::vector<int> bloques;       // numeros de bloque que usa
    std::string fechaCreacion;
    std::string ultimoAcceso;
};

// Una linea del journal
struct EntradaJournal {
    int id = 0;
    bool aplicada = false;  // false = anotada pero aun sin aplicar al disco
    int operacion = OP_CREAR;
    std::string ruta;
    std::string contenido;  // texto (create / write)
    Inodo app;              // datos de la app (install)
};

class FileSystem {
public:
    FileSystem(const std::string& raiz);

    // Consultar una aplicación instalada **
    bool obtenerApp(const std::string& nombre, Inodo& salida);

    // ---- Funciones que usa el main (cada una imprime su resultado) ----
    void cargarCSV(const std::string& archivo);          // instala las apps del CSV
    void listar();                                       // lista todo
    void crear(const std::string& ruta, const std::string& texto);
    void leer(const std::string& ruta);
    void escribir(const std::string& ruta, const std::string& texto);
    void eliminar(const std::string& ruta);
    void ejecutar(const std::string& nombre);            // una app
    void ejecutarTodas();                                // todas las apps
    void verJournal();

private:
    std::string raiz_;
    std::vector<Bloque> disco_;
    std::vector<Inodo> tabla_;
    std::vector<EntradaJournal> journal_;

    // busqueda
    int buscarInodo(const std::string& texto);
    int inodoLibre();
    int bloquesLibres();

    // JSON (el contenido del inodo lo arma to_json en el .cpp)
    // JSON Y PERSISTENCIA
    std::string archivoJson(const Inodo& in);
    void guardarJson(const Inodo& in);

    void guardarEstado();
    void cargarEstado();

    void guardarJournal();

    // lo que de verdad se hace en el disco
    void guardarEnBloques(Inodo& in, const std::string& texto);
    void liberarBloques(Inodo& in);
    void aplicar(const EntradaJournal& e);

    // journal
    void registrar(EntradaJournal e);

    // instalar una app (la usa cargarCSV)
    bool instalar(const Inodo& app, std::string& error);
};

#endif