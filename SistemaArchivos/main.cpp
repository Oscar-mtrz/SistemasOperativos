#include <iostream>
#include <sstream>
#include <string>
#include "SistemaArchivos.h"

using namespace std;

int main() {
    FileSystem fs("simfs");
    cout << "Sistema de Archivos. Escribe 'help'.\n";

    string linea;

    while (true) {
        cout << "fs> ";
        if (!getline(cin, linea)) break;     // lee la linea completa

        // partir la linea:  comando  ruta  texto (el resto)
        string comando, ruta, texto;
        stringstream ss(linea);
        ss >> comando >> ruta;
        getline(ss >> ws, texto);

        if (comando.empty()) {
            continue;                        // linea vacia
        }
        else if (comando == "help") {
            cout << "  load [csv]             instala las apps del CSV (por defecto DatosEntrada.csv)\n"
                    "  ls                     lista archivos\n"
                    "  create <ruta> [texto]  crea un archivo (ruta completa: /docs/a.txt)\n"
                    "  read <ruta>            lee un archivo\n"
                    "  write <ruta> <texto>   reemplaza el contenido\n"
                    "  rm <ruta>              elimina un archivo\n"
                    "  run [app]              ejecuta una app (sin nombre: todas)\n"
                    "  journal                muestra el journal\n"
                    "  exit                   salir\n";
        }
        else if (comando == "load") {
            fs.cargarCSV(ruta.empty() ? "DatosEntrada.csv" : ruta);
        }
        else if (comando == "ls") {
            fs.listar();
        }
        else if (comando == "create") {
            if (ruta.empty()) cout << "uso: create <ruta> [texto]\n";
            else fs.crear(ruta, texto);
        }
        else if (comando == "read") {
            if (ruta.empty()) cout << "uso: read <ruta>\n";
            else fs.leer(ruta);
        }
        else if (comando == "write") {
            if (ruta.empty()) cout << "uso: write <ruta> <texto>\n";
            else fs.escribir(ruta, texto);
        }
        else if (comando == "rm") {
            if (ruta.empty()) cout << "uso: rm <ruta>\n";
            else fs.eliminar(ruta);
        }
        else if (comando == "run") {
            if (ruta.empty()) fs.ejecutarTodas();
            else fs.ejecutar(ruta);
        }
        else if (comando == "journal") {
            fs.verJournal();
        }
        else if (comando == "exit") {
            break;
        }
        else {
            cout << "Comando desconocido. Usa 'help'.\n";
        }
    }
    return 0;
}
