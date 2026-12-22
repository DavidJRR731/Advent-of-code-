#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Instruccion {
    string nombre;
    int tipo; // 0 = hoja (at), 1 = 1 hijo (from), 2 = 2 hijos (between)
    long long x;
    long long y;
    long long dx;
    long long dy;
    string izq;
    string der;
};

struct Nodo {
    string nombre;
    int tipo; // -1 = no definido, 0 = hoja, 1 = 1 hijo, 2 = 2 hijos
    long long x;
    long long y;
    long long dx;
    long long dy;
    int izq; // indice del hijo izquierdo (-1 si no tiene)
    int der; // indice del hijo derecho (-1 si no tiene)
    bool calculado;
};

// Busqueda binaria para convertir un nombre en su indice (0 .. V-1)
int buscarIndice(const vector<string>& nombres, const string& id) {
    int izq = 0;
    int der = (int)nombres.size() - 1;
    while (izq <= der) {
        int med = (izq + der) / 2;
        if (nombres[med] == id) return med;
        if (nombres[med] < id) izq = med + 1;
        else der = med - 1;
    }
    return -1;
}

// Separa un texto "a,b" en dos numeros long long
bool dividirComa(const string& texto, long long& a, long long& b) {
    int coma = 0;
    while (coma < (int)texto.size() && texto[coma] != ',') {
        coma++;
    }
    if (coma == (int)texto.size()) return false;
    a = stoll(texto.substr(0, coma));
    b = stoll(texto.substr(coma + 1));
    return true;
}

// Lee las instrucciones y guarda todos los nombres que aparecen
void leerEntrada(istream& in, vector<Instruccion>& insts, vector<string>& todos) {
    string nombre, verbo, tercera;
    while (in >> nombre >> verbo >> tercera) {
        if (verbo != "is") continue;

        Instruccion inst;
        inst.nombre = nombre;
        inst.tipo = -1;
        inst.x = 0;
        inst.y = 0;
        inst.dx = 0;
        inst.dy = 0;
        inst.izq = "";
        inst.der = "";

        if (tercera == "at") {
            string coords;
            if (!(in >> coords)) break;
            if (!dividirComa(coords, inst.x, inst.y)) continue;
            inst.tipo = 0;
            todos.push_back(nombre);
        } else if (tercera == "between") {
            string ref1, palabraAnd, ref2;
            if (!(in >> ref1 >> palabraAnd >> ref2)) break;
            if (palabraAnd != "and") continue;
            inst.tipo = 2;
            inst.izq = ref1;
            inst.der = ref2;
            todos.push_back(nombre);
            todos.push_back(ref1);
            todos.push_back(ref2);
        } else {
            string palabraFrom, ref;
            if (!(in >> palabraFrom >> ref)) break;
            if (palabraFrom != "from") continue;
            if (!dividirComa(tercera, inst.dx, inst.dy)) continue;
            inst.tipo = 1;
            inst.izq = ref;
            todos.push_back(nombre);
            todos.push_back(ref);
        }

        insts.push_back(inst);
    }
}

// Recorrido en postorden del arbol: primero calcula los hijos y luego el padre.
// La marca 'calculado' evita repetir trabajo si algun nodo se comparte.
bool evaluarPostorden(vector<Nodo>& nodos, int idx) {
    if (idx == -1) return false;
    if (nodos[idx].calculado) return true;
    if (nodos[idx].tipo == -1) return false;

    if (nodos[idx].tipo == 0) {
        nodos[idx].calculado = true;
        return true;
    }

    if (nodos[idx].tipo == 1) {
        if (!evaluarPostorden(nodos, nodos[idx].izq)) return false;
        nodos[idx].x = nodos[nodos[idx].izq].x + nodos[idx].dx;
        nodos[idx].y = nodos[nodos[idx].izq].y + nodos[idx].dy;
        nodos[idx].calculado = true;
        return true;
    }

    if (!evaluarPostorden(nodos, nodos[idx].izq)) return false;
    if (!evaluarPostorden(nodos, nodos[idx].der)) return false;
    nodos[idx].x = (nodos[nodos[idx].izq].x + nodos[nodos[idx].der].x) / 2;
    nodos[idx].y = (nodos[nodos[idx].izq].y + nodos[nodos[idx].der].y) / 2;
    nodos[idx].calculado = true;
    return true;
}

int main(int argc, char* argv[]) {
    vector<Instruccion> insts;
    vector<string> todos;

    if (argc > 1) {
        ifstream f(argv[1]);
        if (!f.is_open()) {
            cerr << "No se pudo abrir " << argv[1] << "\n";
            return 1;
        }
        leerEntrada(f, insts, todos);
    } else {
        leerEntrada(cin, insts, todos);
    }

    if (todos.empty()) {
        cerr << "Entrada vacia.\n";
        return 1;
    }

    // Ordenar y quitar nombres repetidos para asignar indices 0 .. V-1
    sort(todos.begin(), todos.end());
    vector<string> nombres;
    for (int i = 0; i < (int)todos.size(); i++) {
        if (i == 0 || todos[i] != todos[i - 1]) {
            nombres.push_back(todos[i]);
        }
    }

    int V = (int)nombres.size();
    vector<Nodo> nodos(V);
    for (int i = 0; i < V; i++) {
        nodos[i].nombre = nombres[i];
        nodos[i].tipo = -1;
        nodos[i].x = 0;
        nodos[i].y = 0;
        nodos[i].dx = 0;
        nodos[i].dy = 0;
        nodos[i].izq = -1;
        nodos[i].der = -1;
        nodos[i].calculado = false;
    }

    // Rellenar la estructura del arbol (cada nodo apunta a los indices de sus hijos)
    for (int i = 0; i < (int)insts.size(); i++) {
        int id = buscarIndice(nombres, insts[i].nombre);
        nodos[id].tipo = insts[i].tipo;
        nodos[id].x = insts[i].x;
        nodos[id].y = insts[i].y;
        nodos[id].dx = insts[i].dx;
        nodos[id].dy = insts[i].dy;
        if (!insts[i].izq.empty()) nodos[id].izq = buscarIndice(nombres, insts[i].izq);
        if (!insts[i].der.empty()) nodos[id].der = buscarIndice(nombres, insts[i].der);
    }

    int raiz = buscarIndice(nombres, "SHOVEL");
    if (raiz == -1 || !evaluarPostorden(nodos, raiz)) {
        cerr << "No se pudo calcular SHOVEL.\n";
        return 1;
    }

    cout << nodos[raiz].x << "," << nodos[raiz].y << "\n";
    return 0;
}
