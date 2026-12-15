#include "SistemaArchivos.h"

#include <algorithm>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

#include <nlohmann/json.hpp>
#include <rapidcsv.h>

using namespace std;

// ordered_json conserva el orden en que agregamos los campos
using json = nlohmann::ordered_json;

// Nombres de las operaciones (el indice es OP_CREAR, OP_ESCRIBIR, ...)
const char* OPS[] = {"CREATE", "WRITE", "DELETE", "INSTALL"};

//  Ayudantes

// Fecha y hora actual como texto
string ahora() {
    time_t t = time(nullptr);
    ostringstream ss;
    ss << put_time(localtime(&t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

// "/apps/chrome.app" -> "chrome.app"
string nombreDe(const string& ruta) {
    return filesystem::path(ruta).filename().string();
}

// "/apps/chrome.app" -> "/apps"      "/nota.txt" -> "/"
string carpetaDe(const string& ruta) {
    return filesystem::path(ruta).parent_path().generic_string();
}

// "chrome.app" -> "chrome"
string sinExtension(const string& nombre) {
    return filesystem::path(nombre).stem().string();
}

// Escribe un texto en un archivo real (crea las carpetas si no existen)
void escribirArchivo(const string& ruta, const string& texto) {
    filesystem::create_directories(filesystem::path(ruta).parent_path());
    ofstream archivo(ruta);
    archivo << texto << "\n";
}

// Parte un texto en pedazos de TAM_BLOQUE caracteres
vector<string> partirTexto(const string& texto) {
    vector<string> pedazos;
    for (size_t i = 0; i < texto.size(); i += TAM_BLOQUE) {
        pedazos.push_back(texto.substr(i, TAM_BLOQUE));
    }
    return pedazos;
}

// nlohmann lo llama solo cuando haces:  json j = inodo;
void to_json(json& j, const Inodo& in) {
    j["name"] = in.nombre;
    j["path"] = in.ruta;
    j["type"] = in.tipo;
    if (in.tipo == "APP") {
        j["requiredMemoryMB"] = in.memoriaMB;
        j["requiredDiskMB"]   = in.discoMB;
        j["priority"]         = in.prioridad;
        j["ticksRequired"]    = in.ticks;
        j["createTick"]       = in.tickCreacion;
    }
    j["sizeBytes"]      = in.tamanoBytes;
    j["permissions"]    = in.permisos;
    j["inode"]          = in.numero;
    j["blocks"]         = in.bloques;   // el vector se vuelve lista JSON solo
    j["creationDate"]   = in.fechaCreacion;
    j["lastAccessDate"] = in.ultimoAcceso;
}

//  Constructor: disco vacio, tabla de inodos vacia, carpetas reales limpias
FileSystem::FileSystem(const string& raiz) {
    raiz_ = raiz;

    filesystem::create_directories(raiz_ + "/Almacenamiento");
    filesystem::create_directories(raiz_ + "/Ejecucion");

    disco_.resize(NUM_BLOQUES);
    tabla_.resize(MAX_INODOS);

    cargarEstado();

    if (!filesystem::exists(raiz_ + "/journal.log")) {
        guardarJournal();
    }

    cout << "Sistema de archivos inicializado.\n";
}

// BUSQUDA
// Busca un inodo por ruta o por nombre. Devuelve su posicion o -1
int FileSystem::buscarInodo(const string& texto) {
    auto it = find_if(tabla_.begin(), tabla_.end(), [&](const Inodo& in) {
        return in.usado && (in.ruta == texto || in.nombre == texto);
    });
    return it == tabla_.end() ? -1 : (int)(it - tabla_.begin());
}
int FileSystem::inodoLibre() {
    auto it = find_if(tabla_.begin(), tabla_.end(), [](const Inodo& in) { return !in.usado; });
    return it == tabla_.end() ? -1 : (int)(it - tabla_.begin());
}
int FileSystem::bloquesLibres() {
    return (int)count_if(disco_.begin(), disco_.end(), [](const auto& b) { return !b.usado; });
}

//  JSON del inodo  ->  simfs/Almacenamiento/<carpeta>/<nombre>_Inodo.json
string FileSystem::archivoJson(const Inodo& in) {
    string ruta = raiz_ + "/Almacenamiento";
    string carpeta = carpetaDe(in.ruta);
    if (carpeta != "/") ruta += carpeta;   // carpeta ya empieza con '/'

    string base = in.nombre;
    if (in.tipo == "APP") base = sinExtension(in.nombre);
    return ruta + "/" + base + "_Inodo.json";
}
void FileSystem::guardarJson(const Inodo& in) {
    escribirArchivo(archivoJson(in), json(in).dump(4));
}

void FileSystem::guardarEstado() {
    json estado;

    estado["inodos"] = json::array();
    estado["bloques"] = json::array();

    // Guardar inodos
    for (const auto& in : tabla_) {
        json j;

        j["usado"] = in.usado;
        j["numero"] = in.numero;
        j["nombre"] = in.nombre;
        j["ruta"] = in.ruta;
        j["tipo"] = in.tipo;

        j["memoriaMB"] = in.memoriaMB;
        j["discoMB"] = in.discoMB;
        j["prioridad"] = in.prioridad;
        j["ticks"] = in.ticks;
        j["tickCreacion"] = in.tickCreacion;

        j["tamanoBytes"] = in.tamanoBytes;
        j["permisos"] = in.permisos;
        j["bloques"] = in.bloques;

        j["fechaCreacion"] = in.fechaCreacion;
        j["ultimoAcceso"] = in.ultimoAcceso;

        estado["inodos"].push_back(j);
    }

    // Guardar bloques
    for (const auto& b : disco_) {
        json j;

        j["usado"] = b.usado;
        j["datos"] = b.datos;

        estado["bloques"].push_back(j);
    }

    escribirArchivo(
        raiz_ + "/estado.json",
        estado.dump(4)
    );
}

void FileSystem::cargarEstado() {
    string ruta = raiz_ + "/estado.json";

    if (!filesystem::exists(ruta)) {
        return;
    }

    ifstream archivo(ruta);

    if (!archivo.is_open()) {
        cout << "No se pudo cargar el estado anterior.\n";
        return;
    }

    try {
        json estado;
        archivo >> estado;

        if (!estado.contains("inodos") ||
            !estado.contains("bloques") ||
            !estado["inodos"].is_array() ||
            !estado["bloques"].is_array() ||
            estado["inodos"].size() != tabla_.size() ||
            estado["bloques"].size() != disco_.size()) {
            cout << "El archivo de estado tiene un formato invalido.\n";
            return;
        }

        // Recuperar inodos
        for (size_t i = 0; i < tabla_.size(); i++) {
            const auto& j = estado["inodos"][i];
            Inodo& in = tabla_[i];

            in.usado = j.at("usado").get<bool>();
            in.numero = j.at("numero").get<int>();
            in.nombre = j.at("nombre").get<string>();
            in.ruta = j.at("ruta").get<string>();
            in.tipo = j.at("tipo").get<string>();

            in.memoriaMB = j.at("memoriaMB").get<int>();
            in.discoMB = j.at("discoMB").get<int>();
            in.prioridad = j.at("prioridad").get<int>();
            in.ticks = j.at("ticks").get<int>();
            in.tickCreacion = j.at("tickCreacion").get<int>();

            in.tamanoBytes = j.at("tamanoBytes").get<int>();
            in.permisos = j.at("permisos").get<string>();
            in.bloques = j.at("bloques").get<vector<int>>();

            in.fechaCreacion = j.at("fechaCreacion").get<string>();
            in.ultimoAcceso = j.at("ultimoAcceso").get<string>();
        }

        // Recuperar bloques
        for (size_t i = 0; i < disco_.size(); i++) {
            const auto& j = estado["bloques"][i];

            disco_[i].usado = j.at("usado").get<bool>();
            disco_[i].datos = j.at("datos").get<string>();
        }

        cout << "Estado anterior recuperado correctamente.\n";

    } catch (const exception& e) {
        cout << "Error al recuperar estado: "
             << e.what() << "\n";
    }
}

//  Bloques
// Parte el texto, busca bloques libres y guarda un pedazo en cada uno
void FileSystem::guardarEnBloques(Inodo& in, const string& texto) {
    vector<string> pedazos = partirTexto(texto);
    in.bloques.clear();

    int siguiente = 0;   // por donde sigue la busqueda de bloques libres
    for (size_t i = 0; i < pedazos.size(); i++) {
        while (disco_[siguiente].usado) siguiente++;   // ya validamos que hay espacio
        disco_[siguiente].usado = true;
        disco_[siguiente].datos = pedazos[i];
        in.bloques.push_back(siguiente);
    }
    in.tamanoBytes = (int)texto.size();
}
// Libera todos los bloques que usa el inodo
void FileSystem::liberarBloques(Inodo& in) {
    for (size_t i = 0; i < in.bloques.size(); i++) {
        int b = in.bloques[i];
        disco_[b].usado = false;
        disco_[b].datos = "";
    }
    in.bloques.clear();
}

//  JOURNAL (write-ahead log)
void FileSystem::guardarJournal() {
    string texto = "# id | aplicada | operacion | ruta\n";
    for (auto& e : journal_)
        texto += to_string(e.id) + " | " + (e.aplicada ? "SI" : "NO") + " | " + OPS[e.operacion] + " | " + e.ruta + "\n";
    escribirArchivo(raiz_ + "/journal.log", texto);
}

// Aplica una entrada del journal al disco (aqui se crean/borran los inodos de verdad)
void FileSystem::aplicar(const EntradaJournal& e) {
    if (e.operacion == OP_CREAR) {
        int pos = inodoLibre();
        Inodo& in = tabla_[pos];
        in = Inodo();
        in.usado = true;
        in.numero = PRIMER_INODO + pos;
        in.nombre = nombreDe(e.ruta);
        in.ruta = e.ruta;
        in.fechaCreacion = ahora();
        in.ultimoAcceso = in.fechaCreacion;
        guardarEnBloques(in, e.contenido);
        guardarJson(in);
    }

    if (e.operacion == OP_ESCRIBIR) {
        Inodo& in = tabla_[buscarInodo(e.ruta)];
        liberarBloques(in);
        guardarEnBloques(in, e.contenido);
        in.ultimoAcceso = ahora();
        guardarJson(in);
    }

    if (e.operacion == OP_ELIMINAR) {
        Inodo& in = tabla_[buscarInodo(e.ruta)];
        filesystem::remove(archivoJson(in));
        liberarBloques(in);
        in = Inodo();   // inodo vacio otra vez
    }

    if (e.operacion == OP_INSTALAR) {
        int pos = inodoLibre();
        Inodo& in = tabla_[pos];
        in = e.app;
        in.usado = true;
        in.numero = PRIMER_INODO + pos;
        in.tipo = "APP";
        in.fechaCreacion = ahora();
        in.ultimoAcceso = in.fechaCreacion;
        in.bloques.clear();
        in.tamanoBytes = 0;

        // un bloque por cada 40 MB; cada bloque guarda una marca de la instalacion
        int cuantos = (in.discoMB + MB_POR_BLOQUE - 1) / MB_POR_BLOQUE;
        for (int i = 1; i <= cuantos; i++) {
            int b = 0;
            while (disco_[b].usado) b++;   // primer bloque libre
            disco_[b].usado = true;
            disco_[b].datos = in.nombre + " parte " + to_string(i) + "/" + to_string(cuantos);
            in.bloques.push_back(b);
            in.tamanoBytes += (int)disco_[b].datos.size();
        }
        guardarJson(in);
    }
}

void FileSystem::registrar(EntradaJournal e) {
    e.id = (int)journal_.size() + 1;
    journal_.push_back(e);
    guardarJournal();
    aplicar(journal_.back());
    guardarEstado();
    journal_.back().aplicada = true;
    guardarJournal();
}

//  Operaciones (primero validan, luego pasan por el journal)
void FileSystem::crear(const string& ruta, const string& texto) {
    if (ruta.size() < 2 || ruta[0] != '/') { cout << "create: la ruta debe empezar con '/' (ej: /docs/a.txt)\n"; return; }
    if (buscarInodo(ruta) >= 0) { cout << "create: ya existe " << ruta << "\n"; return; }
    if (inodoLibre() < 0) { cout << "create: no hay inodos libres\n"; return; }
    if ((int)partirTexto(texto).size() > bloquesLibres()) { cout << "create: no hay bloques libres\n"; return; }

    EntradaJournal e;
    e.operacion = OP_CREAR;
    e.ruta = ruta;
    e.contenido = texto;

    registrar(e);
}

void FileSystem::escribir(const string& ruta, const string& texto) {
    int pos = buscarInodo(ruta);
    if (pos < 0) { cout << "write: no existe " << ruta << "\n"; return; }
    if (tabla_[pos].tipo == "APP") { cout << "write: las apps no se modifican\n"; return; }
    // bloques disponibles = libres + los que ya usa este archivo
    if ((int)partirTexto(texto).size() > bloquesLibres() + (int)tabla_[pos].bloques.size()) {
        cout << "write: no hay bloques libres\n";
        return;
    }

    EntradaJournal e;
    e.operacion = OP_ESCRIBIR;
    e.ruta = tabla_[pos].ruta;
    e.contenido = texto;

    registrar(e);
}

void FileSystem::eliminar(const string& ruta) {
    int pos = buscarInodo(ruta);
    if (pos < 0) { cout << "rm: no existe " << ruta << "\n"; return; }

    EntradaJournal e;
    e.operacion = OP_ELIMINAR;
    e.ruta = tabla_[pos].ruta;

    registrar(e);
}

void FileSystem::leer(const string& ruta) {
    int pos = buscarInodo(ruta);
    if (pos < 0) { cout << "read: no existe " << ruta << "\n"; return; }

    string texto = "";
    for (size_t i = 0; i < tabla_[pos].bloques.size(); i++) {
        texto += disco_[tabla_[pos].bloques[i]].datos;
    }
    cout << texto << "\n";
}

void FileSystem::listar() {
    int cuenta = 0;
    for (int i = 0; i < MAX_INODOS; i++) {
        if (!tabla_[i].usado) continue;
        cout << tabla_[i].ruta << "  inodo=" << tabla_[i].numero << "  " << tabla_[i].tipo
             << "  " << tabla_[i].tamanoBytes << "B  bloques=" << tabla_[i].bloques.size() << "\n";
        cuenta++;
    }
    if (cuenta == 0) cout << "(vacio)\n";
}

bool FileSystem::instalar(const Inodo& app, string& error) {
    if (buscarInodo(app.ruta) >= 0) { error = "ya existe " + app.ruta; return false; }
    if (inodoLibre() < 0) { error = "no hay inodos libres"; return false; }
    int cuantos = (app.discoMB + MB_POR_BLOQUE - 1) / MB_POR_BLOQUE;
    if (app.discoMB <= 0) { error = "RequiredDiskMB invalido"; return false; }
    if (cuantos > bloquesLibres()) { error = "no hay espacio en disco"; return false; }

    EntradaJournal e;
    e.operacion = OP_INSTALAR;
    e.ruta = app.ruta;
    e.app = app;
    registrar(e);
    return true;
}

//  CSV: ProcessName,Priority,RequiredMemoryMB,RequiredDiskMB,TicksRequired,InstallPath,CreateTick
//  Se lee por nombre de columna, asi que el orden de las columnas no importa.
void FileSystem::cargarCSV(const string& archivo) {
    try {
        rapidcsv::Document doc(archivo,
            rapidcsv::LabelParams(0, -1),                   // fila 0 = encabezados
            rapidcsv::SeparatorParams(',', true),           // true = quitar espacios
            rapidcsv::ConverterParams(),
            rapidcsv::LineReaderParams(false, '#', true));  // saltar lineas vacias

        int instaladas = 0;
        for (size_t i = 0; i < doc.GetRowCount(); i++) {
            try {
                Inodo app;
                app.nombre       = doc.GetCell<string>("ProcessName", i);
                app.prioridad    = doc.GetCell<int>("Priority", i);
                app.memoriaMB    = doc.GetCell<int>("RequiredMemoryMB", i);
                app.discoMB      = doc.GetCell<int>("RequiredDiskMB", i);
                app.ticks        = doc.GetCell<int>("TicksRequired", i);
                app.tickCreacion = doc.GetCell<int>("CreateTick", i);
                app.ruta         = doc.GetCell<string>("InstallPath", i) + "/" + app.nombre;

                string error;
                if (instalar(app, error)) instaladas++;
                else cout << app.nombre << ": " << error << "\n";
            } catch (const exception&) {
                cout << "Fila " << i + 2 << " invalida\n";   // +2: encabezado y base 1
            }
        }
        cout << instaladas << " app(s) instalada(s)\n";
    } catch (const exception&) {
        cout << "No se pudo abrir " << archivo << "\n";
    }
}

// Kernel podrá pedir los datos de una aplicación instalada **
bool FileSystem::obtenerApp(
    const std::string& nombre,
    Inodo& salida
) {
    int pos = buscarInodo(nombre);

    if (pos < 0) {
        return false;
    }

    if (tabla_[pos].tipo != "APP") {
        return false;
    }

    salida = tabla_[pos];
    return true;
}

//  Ejecutar una app: crea simfs/Ejecucion/<app>.exe.json (formato PCBInput)
void FileSystem::ejecutar(const string& nombre) {
    int pos = buscarInodo(nombre);
    if (pos < 0) { cout << "run: no existe " << nombre << "\n"; return; }
    Inodo& in = tabla_[pos];
    if (in.tipo != "APP") { cout << "run: " << in.nombre << " no es una app\n"; return; }

    json j = {
        {"name", in.nombre},
        {"requiredMemoryMB", in.memoriaMB},
        {"priority", in.prioridad},
        {"ticksRequired", in.ticks},
        {"status", "NEW"}
    };
    escribirArchivo(raiz_ + "/Ejecucion/" + sinExtension(in.nombre) + ".exe.json", j.dump(4));

    in.ultimoAcceso = ahora();
    guardarJson(in);
    cout << in.nombre << " -> Ejecucion/ (NEW)\n";
}

//  Ejecutar todas las apps (en el orden en que fueron instaladas)
void FileSystem::ejecutarTodas() {
    int cuenta = 0;
    for (int i = 0; i < MAX_INODOS; i++) {
        if (tabla_[i].usado && tabla_[i].tipo == "APP") {
            ejecutar(tabla_[i].ruta);
            cuenta++;
        }
    }
    if (cuenta == 0) cout << "(no hay apps, usa 'load')\n";
}

//  Journal: ver
void FileSystem::verJournal() {
    if (journal_.empty()) cout << "(journal vacio)\n";
    for (auto& e : journal_)
        cout << "#" << e.id << "  " << (e.aplicada ? "SI" : "NO") << "  " << OPS[e.operacion] << "  " << e.ruta << "\n";
}
