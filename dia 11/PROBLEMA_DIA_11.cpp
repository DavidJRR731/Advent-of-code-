#include <iostream>
#include <sstream>
#include <string>
#include <climits>

using namespace std;

struct Instruccion {
    char op;        // '+' (acc + x) o '-' (x - acc)
    long long x;    // constante X (long long porque el input supera int)
    char cond;      // ' ' (sin if), '<' o '>'
    long long y;    // umbral de la condición

    bool parsear(const string& linea) {
        istringstream iss(linea);   // separa la línea por espacios
        string tok, eq, op1, signo, op2, numStr;
        if (!(iss >> tok >> eq >> op1 >> signo >> op2) || tok != "acc" || eq != "=") {
            return false;
        }
        if (op1 == "acc" && signo == "+") {
            op = '+';
            numStr = op2;
        } else if (signo == "-" && op2 == "acc") {
            op = '-';
            numStr = op1;
        } else {
            return false;
        }
        istringstream conv(numStr);
        if (!(conv >> x)) {
            return false;
        }
        cond = ' ';                 // por defecto se ejecuta siempre
        y = 0;
        string kwIf, var, comp;
        if (iss >> kwIf >> var >> comp >> y &&
            kwIf == "if" && var == "acc" && (comp == "<" || comp == ">")) {
            cond = comp[0];
        }
        return true;
    }

    long long aplicar(long long acc) const {
        if ((cond == '<' && acc >= y) || (cond == '>' && acc <= y)) {
            return acc;             // no cumple el if, queda igual
        }
        if (op == '+') {
            return acc + x;
        }
        return x - acc;
    }

    // Recorta [nl, nr] a los enteros que cumplen (o niegan) el if
    void recortar(long long& nl, long long& nr, bool cumplida) const {
        if (cond == '<') {
            if (cumplida && y - 1 < nr) { nr = y - 1; }         // acc <= Y - 1
            else if (!cumplida && y > nl) { nl = y; }           // acc >= Y
        } else if (cond == '>') {
            if (cumplida && y + 1 > nl) { nl = y + 1; }         // acc >= Y + 1
            else if (!cumplida && y < nr) { nr = y; }           // acc <= Y
        }
    }
};

struct Intervalo {
    long long l, r;                 // rango cerrado [l, r]
};

// Array dinámico propio (sin std::vector) reutilizable para instrucciones e intervalos
template <typename T>
class Lista {
private:
    T* datos;
    int tam, cap;

    void ampliar() {
        cap = cap * 2;              // duplica capacidad al llenarse
        T* nuevo = new T[cap];
        for (int i = 0; i < tam; i++) { nuevo[i] = datos[i]; }
        delete[] datos;             // libera el bloque anterior
        datos = nuevo;
    }

public:
    Lista(int capInicial = 16) : datos(new T[capInicial]), tam(0), cap(capInicial) {}
    ~Lista() { delete[] datos; }    // evita fugas de memoria

    void agregar(const T& elem) {
        if (tam == cap) { ampliar(); }
        datos[tam] = elem;
        tam++;
    }
    void limpiar() { tam = 0; }     // vacía sin liberar memoria
    void recortarTam(int n) { tam = n; }
    int size() const { return tam; }
    T& operator[](int i) { return datos[i]; }
    const T& operator[](int i) const { return datos[i]; }

    void intercambiar(Lista<T>& otra) {
        // Intercambia solo punteros y contadores en O(1), sin copiar datos
        T* td = datos;  datos = otra.datos;  otra.datos = td;
        int tt = tam;   tam = otra.tam;      otra.tam = tt;
        int tc = cap;   cap = otra.cap;      otra.cap = tc;
    }
};

class ProgramaLogistico {
private:
    Lista<Instruccion> prog;

    // Divide y Vencerás: Merge Sort propio ordenado por extremo izquierdo l
    void mergeSort(Lista<Intervalo>& v, int izq, int der, Intervalo* aux) const {
        if (izq >= der) {
            return;                 // caso base: 0 o 1 intervalo
        }
        int mid = izq + (der - izq) / 2;
        mergeSort(v, izq, mid, aux);
        mergeSort(v, mid + 1, der, aux);

        int i = izq, j = mid + 1, k = izq;
        while (i <= mid && j <= der) {
            if (v[i].l < v[j].l || (v[i].l == v[j].l && v[i].r <= v[j].r)) {
                aux[k] = v[i]; i++;
            } else {
                aux[k] = v[j]; j++;
            }
            k++;
        }
        while (i <= mid) { aux[k] = v[i]; i++; k++; }
        while (j <= der) { aux[k] = v[j]; j++; k++; }
        for (int p = izq; p <= der; p++) { v[p] = aux[p]; }
    }

    void ordenarYFusionar(Lista<Intervalo>& v) const {
        if (v.size() <= 1) {
            return;
        }
        Intervalo* aux = new Intervalo[v.size()];
        mergeSort(v, 0, v.size() - 1, aux);
        delete[] aux;

        int esc = 0;                // último intervalo consolidado
        for (int leer = 1; leer < v.size(); leer++) {
            bool seUnen = v[leer].l <= v[esc].r ||
                          (v[esc].r < LLONG_MAX && v[leer].l == v[esc].r + 1);
            if (seUnen) {
                if (v[leer].r > v[esc].r) { v[esc].r = v[leer].r; }
            } else {
                esc++;
                v[esc] = v[leer];
            }
        }
        v.recortarTam(esc + 1);
    }

public:
    bool cargarDesdeEntrada() {
        string linea, primera;
        while (getline(cin, linea)) {
            istringstream check(linea);
            if (!(check >> primera)) {      // línea vacía (espacios o \r)
                if (prog.size() > 0) { break; }
                continue;
            }
            Instruccion inst;
            if (inst.parsear(linea)) { prog.agregar(inst); }
        }
        return prog.size() > 0;
    }

    int numInstrucciones() const { return prog.size(); }

    long long ejecutarParte1(long long entrada) const {
        long long acc = entrada;
        for (int i = 0; i < prog.size(); i++) {
            acc = prog[i].aplicar(acc);     // simula de arriba abajo
        }
        return acc;
    }

    // Parte 2: parte de [objetivo, objetivo] y deshace el programa al revés
    long long resolverParte2(long long objetivo, int& intervalosFinales) const {
        Lista<Intervalo> actual, sig;
        actual.agregar({objetivo, objetivo});

        for (int i = prog.size() - 1; i >= 0; i--) {
            const Instruccion& inst = prog[i];
            sig.limpiar();
            for (int j = 0; j < actual.size(); j++) {
                Intervalo iv = actual[j];

                // Rama A: sí entró en el if -> invertimos la operación
                long long nlA, nrA;
                if (inst.op == '+') {       // u + x en [l, r] <=> u en [l-x, r-x]
                    nlA = iv.l - inst.x;
                    nrA = iv.r - inst.x;
                } else {                    // x - u en [l, r] <=> u en [x-r, x-l]
                    nlA = inst.x - iv.r;
                    nrA = inst.x - iv.l;
                }
                inst.recortar(nlA, nrA, true);
                if (nlA <= nrA) { sig.agregar({nlA, nrA}); }

                // Rama B: si hay condición, pudo no cumplirse (sin cambios)
                if (inst.cond != ' ') {
                    long long nlB = iv.l, nrB = iv.r;
                    inst.recortar(nlB, nrB, false);
                    if (nlB <= nrB) { sig.agregar({nlB, nrB}); }
                }
            }
            ordenarYFusionar(sig);          // evita solapes y duplicados
            actual.intercambiar(sig);
            if (actual.size() == 0) {
                intervalosFinales = 0;
                return 0;
            }
        }

        long long total = 0;
        for (int i = 0; i < actual.size(); i++) {
            total = total + (actual[i].r - actual[i].l) + 1;
        }
        intervalosFinales = actual.size();
        return total;
    }
};

int main() {
    ProgramaLogistico programa;
    if (!programa.cargarDesdeEntrada()) {
        cout << "No se leyeron instrucciones validas." << endl;
        return 0;
    }
    const long long OBJETIVO = 2026;
    int numIntervalos = 0;
    long long p1 = programa.ejecutarParte1(OBJETIVO);
    long long p2 = programa.resolverParte2(OBJETIVO, numIntervalos);

    cout << "Instrucciones cargadas: " << programa.numInstrucciones() << "\n\n";
    cout << "Parte 1 (entrada 2026): " << p1 << "\n";
    cout << "Parte 2 (IDs validos):  " << p2 << "\n";
    cout << "Intervalos disjuntos:   " << numIntervalos << endl;
    return 0;
}
