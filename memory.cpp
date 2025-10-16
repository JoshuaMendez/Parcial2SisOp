#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
using namespace std;

struct Bloque {
    bool libre;
    char proceso;
    int inicio;
    int tam;
};

class Memoria {
private:
    vector<Bloque> bloques;
    int tam_total;
    string algoritmo;
    const int unidad_asignacion = 8; // tamaño base de asignación

public:
    Memoria(int tam, string alg) {
        tam_total = tam;
        algoritmo = alg;
        bloques.push_back({true, '_', 0, tam});
    }

    void asignar(char proceso, int tam) {
        int idx = -1;

        if (algoritmo == "first") {
            for (int i = 0; i < bloques.size(); i++) {
                if (bloques[i].libre && bloques[i].tam >= tam) {
                    idx = i;
                    break;
                }
            }
        } else if (algoritmo == "best") {
            int min_espacio = tam_total + 1;
            for (int i = 0; i < bloques.size(); i++) {
                if (bloques[i].libre && bloques[i].tam >= tam && bloques[i].tam < min_espacio) {
                    idx = i;
                    min_espacio = bloques[i].tam;
                }
            }
        } else if (algoritmo == "worst") {
            int max_espacio = -1;
            for (int i = 0; i < bloques.size(); i++) {
                if (bloques[i].libre && bloques[i].tam >= tam && bloques[i].tam > max_espacio) {
                    idx = i;
                    max_espacio = bloques[i].tam;
                }
            }
        }

        if (idx == -1) {
            cout << "No hay espacio suficiente para el proceso " << proceso << "\n";
            return;
        }

        Bloque b = bloques[idx];
        bloques[idx].libre = false;
        bloques[idx].proceso = proceso;
        bloques[idx].tam = tam;

        if (b.tam > tam) {
            Bloque nuevo = {true, '_', b.inicio + tam, b.tam - tam};
            bloques.insert(bloques.begin() + idx + 1, nuevo);
        }
        cout << "Proceso " << proceso << " asignado con " << tam << " unidades (" << algoritmo << ")\n";
    }

    void liberar(char proceso) {
        bool encontrado = false;
        for (auto &b : bloques) {
            if (!b.libre && b.proceso == proceso) {
                b.libre = true;
                b.proceso = '_';
                encontrado = true;
            }
        }
        if (!encontrado) {
            cout << "Proceso " << proceso << " no encontrado.\n";
            return;
        }

        vector<Bloque> nuevo;
        for (int i = 0; i < bloques.size(); i++) {
            if (!nuevo.empty() && nuevo.back().libre && bloques[i].libre) {
                nuevo.back().tam += bloques[i].tam;
            } else {
                nuevo.push_back(bloques[i]);
            }
        }
        bloques = nuevo;
        cout << "Proceso " << proceso << " liberado.\n";
    }

    void calcularFragmentacion() {
        int frag_interna = 0;
        int frag_externa = 0;

        for (auto &b : bloques) {
            if (b.libre) frag_externa += b.tam;
            else {
                int asignado = ((b.tam + unidad_asignacion - 1) / unidad_asignacion) * unidad_asignacion;
                frag_interna += (asignado - b.tam);
            }
        }

        cout << "\n--- Reporte de fragmentación ---\n";
        cout << "Fragmentación interna: " << frag_interna << " unidades\n";
        cout << "Fragmentación externa: " << frag_externa << " unidades\n";
        cout << "-------------------------------\n";
    }

    void mostrar() {
        cout << "\n=== Mapa de memoria ===\n";
        for (auto &b : bloques) {
            cout << "[";
            for (int i = 0; i < b.tam; i++) {
                cout << (b.libre ? '_' : b.proceso);
            }
            cout << "]";
        }
        cout << "\n=======================\n";

        cout << "# salida\n";
        for (auto &b : bloques) {
            if (b.libre) cout << "[Libre:" << b.tam << "]";
            else cout << "[P" << b.proceso << ":" << b.tam << "]";
        }
        cout << "\n";

        calcularFragmentacion();
    }
};

int main() {
    int tam;
    string algoritmo;

    cout << "Ingrese el tamaño total de memoria (mínimo 100): ";
    cin >> tam;
    if (tam < 100) tam = 100;

    cout << "Ingrese algoritmo (first / best / worst): ";
    cin >> algoritmo;
    transform(algoritmo.begin(), algoritmo.end(), algoritmo.begin(), ::tolower);

    Memoria mem(tam, algoritmo);

    cout << "Ingrese comandos (A <proceso> <tam>, L <proceso>, M):\n";
    string linea;
    cin.ignore();
    while (getline(cin, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        char comando, proceso;
        int tamProc;
        ss >> comando;

        switch (comando) {
            case 'A':
                ss >> proceso >> tamProc;
                mem.asignar(proceso, tamProc);
                break;
            case 'L':
                ss >> proceso;
                mem.liberar(proceso);
                break;
            case 'M':
                mem.mostrar();
                break;
            default:
                cout << "Comando inválido.\n";
        }
    }
    return 0;
}
