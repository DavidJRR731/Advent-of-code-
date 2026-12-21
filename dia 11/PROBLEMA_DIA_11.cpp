#include <iostream>
#include <sstream>
#include <string>
#include <climits>

using namespace std;

enum TipoOp { SUMAR, REFLEJAR };        // acc = acc + X  |  acc = X - acc
enum TipoCond { NINGUNA, MENOR, MAYOR }; // sin if, if acc < Y, if acc > Y

class Instruccion {
private:
    TipoOp op;          // tipo de operación aritmética
    long long x;        // constante X (long long porque el input supera int)
    TipoCond cond;      // condición opcional
    long long y;        // umbral Y de la condición

public:
    Instruccion() {
        op = SUMAR;
        x = 0;
        cond = NINGUNA;
        y = 0;
    }

    TipoOp getOp() const {
        return op;
    }

    long long getX() const {
        return x;
    }

    TipoCond getCond() const {
        return cond;
    }

    long long getY() const {
        return y;
    }

    bool parsear(const string& linea) {
        istringstream iss(linea);   // separa la línea en palabras/números
        string tok, eq, op1, signo, op2;

        if (!(iss >> tok >> eq >> op1 >> signo >> op2)) {
            return false;           // línea incompleta
        }
        if (tok != "acc" || eq != "=") {
            return false;           // no es una asignación válida a acc
        }

        if (op1 == "acc" && signo == "+") {
            op = SUMAR;             // formato: acc = acc + X
            istringstream conv(op2);
            if (!(conv >> x)) {
                return false;
            }
        } else if (signo == "-" && op2 == "acc") {
            op = REFLEJAR;          // formato: acc = X - acc
            istringstream conv(op1);
            if (!(conv >> x)) {
                return false;
            }
        } else {
            return false;
        }

        cond = NINGUNA;             // por defecto se ejecuta siempre
        y = 0;

        string kwIf, varCond, comp;
        long long umbral = 0;
        if (iss >> kwIf >> varCond >> comp >> umbral) {   // guarda opcional: if acc <|> Y
            if (kwIf == "if" && varCond == "acc") {
                if (comp == "<") {
                    cond = MENOR;
                    y = umbral;
                } else if (comp == ">") {
                    cond = MAYOR;
                    y = umbral;
                }
            }
        }

        return true;
    }

    bool cumpleCondicion(long long acc) const {
        if (cond == NINGUNA) {
            return true;
        }
        if (cond == MENOR) {
            return acc < y;
        }
        return acc > y;
    }

    long long aplicar(long long acc) const {
        if (!cumpleCondicion(acc)) {
            return acc;             // si no se cumple el if, no cambia
        }
        if (op == SUMAR) {
            return acc + x;
        } else {
            return x - acc;
        }
    }

    // Recorta [nl, nr] a los enteros que cumplen (o no) el if al ir hacia atrás
    void recortarPorCondicion(long long& nl, long long& nr, bool cumplida) const {
        if (cond == NINGUNA) {
            return;
        }

        if (cond == MENOR) {                // condición original: acc < Y
            if (cumplida) {
                if (y - 1 < nr) {
                    nr = y - 1;             // en enteros: acc <= Y - 1
                }
            } else {
                if (y > nl) {
                    nl = y;                 // negación: acc >= Y
                }
            }
        } else {                            // condición original: acc > Y
            if (cumplida) {
                if (y + 1 > nl) {
                    nl = y + 1;             // en enteros: acc >= Y + 1
                }
            } else {
                if (y < nr) {
                    nr = y;                 // negación: acc <= Y
                }
            }
        }
    }
};

class ListaInstrucciones {
private:
    Instruccion* datos;     // array dinámico propio (sin std::vector)
    int tamano;             // instrucciones guardadas
    int capacidad;          // espacio reservado

    void ampliar() {
        int nuevaCap;
        if (capacidad == 0) {
            nuevaCap = 16;
        } else {
            nuevaCap = capacidad * 2;   // duplica la capacidad para insertar rápido
        }

        Instruccion* nuevo = new Instruccion[nuevaCap];
        for (int i = 0; i < tamano; i++) {
            nuevo[i] = datos[i];
        }
        delete[] datos;                 // libera el bloque anterior
        datos = nuevo;
        capacidad = nuevaCap;
    }

public:
    ListaInstrucciones(int capInicial = 16) {
        capacidad = capInicial;
        tamano = 0;
        datos = new Instruccion[capacidad];
    }

    ~ListaInstrucciones() {
        delete[] datos;                 // libera memoria al destruirse
    }

    void agregar(const Instruccion& inst) {
        if (tamano == capacidad) {
            ampliar();
        }
        datos[tamano] = inst;
        tamano++;
    }

    int size() const {
        return tamano;
    }

    const Instruccion& obtener(int idx) const {
        return datos[idx];
    }
};

class Intervalo {
public:
    long long l;    // extremo izquierdo incluido
    long long r;    // extremo derecho incluido -> rango [l, r]

    Intervalo() {
        l = 0;
        r = 0;
    }

    Intervalo(long long izq, long long der) {
        l = izq;
        r = der;
    }

    long long longitud() const {
        return (r - l) + 1;     // +1 porque los dos extremos están incluidos
    }
};

class ListaIntervalos {
private:
    Intervalo* datos;       // array dinámico propio de rangos [l, r]
    int tamano;             // intervalos activos
    int capacidad;          // capacidad reservada

    void ampliar() {
        int nuevaCap;
        if (capacidad == 0) {
            nuevaCap = 16;
        } else {
            nuevaCap = capacidad * 2;
        }

        Intervalo* nuevo = new Intervalo[nuevaCap];
        for (int i = 0; i < tamano; i++) {
            nuevo[i] = datos[i];
        }
        delete[] datos;
        datos = nuevo;
        capacidad = nuevaCap;
    }

    // Divide y Vencerás: Merge Sort propio ordenado por extremo izquierdo l
    void mergeSort(int izq, int der, Intervalo* aux) {
        if (izq >= der) {
            return;                     // caso base: 0 o 1 elemento ya ordenado
        }

        int mid = izq + (der - izq) / 2; // divide en dos mitades
        mergeSort(izq, mid, aux);        // ordena la mitad izquierda
        mergeSort(mid + 1, der, aux);    // ordena la mitad derecha

        int i = izq;
        int j = mid + 1;
        int k = izq;

        // Combina las dos mitades ordenando por l (y por r en caso de empate)
        while (i <= mid && j <= der) {
            if (datos[i].l < datos[j].l ||
                (datos[i].l == datos[j].l && datos[i].r <= datos[j].r)) {
                aux[k] = datos[i];
                i++;
            } else {
                aux[k] = datos[j];
                j++;
            }
            k++;
        }

        while (i <= mid) {              // copia lo que quede en la izquierda
            aux[k] = datos[i];
            i++;
            k++;
        }

        while (j <= der) {              // copia lo que quede en la derecha
            aux[k] = datos[j];
            j++;
            k++;
        }

        for (int p = izq; p <= der; p++) {
            datos[p] = aux[p];          // vuelca el tramo ordenado al array real
        }
    }

public:
    ListaIntervalos(int capInicial = 16) {
        capacidad = capInicial;
        tamano = 0;
        datos = new Intervalo[capacidad];
    }

    ~ListaIntervalos() {
        delete[] datos;
    }

    void agregar(const Intervalo& iv) {
        if (tamano == capacidad) {
            ampliar();
        }
        datos[tamano] = iv;
        tamano++;
    }

    void limpiar() {
        tamano = 0;                     // vacía sin liberar para reutilizar memoria
    }

    int size() const {
        return tamano;
    }

    const Intervalo& obtener(int idx) const {
        return datos[idx];
    }

    void intercambiar(ListaIntervalos& otra) {
        // Intercambia solo los punteros y contadores sin copiar los elementos
        Intervalo* tmpDatos = datos;
        int tmpTam = tamano;
        int tmpCap = capacidad;

        datos = otra.datos;
        tamano = otra.tamano;
        capacidad = otra.capacidad;

        otra.datos = tmpDatos;
        otra.tamano = tmpTam;
        otra.capacidad = tmpCap;
    }

    void ordenarYFusionar() {
        if (tamano <= 1) {
            return;                     // nada que ordenar ni fusionar
        }

        Intervalo* aux = new Intervalo[tamano]; // memoria temporal para Merge Sort
        mergeSort(0, tamano - 1, aux);
        delete[] aux;

        int escribir = 0;               // último intervalo consolidado
        for (int leer = 1; leer < tamano; leer++) {
            bool seSolapan = (datos[leer].l <= datos[escribir].r);
            bool sonContiguos = (datos[escribir].r < LLONG_MAX &&
                                 datos[leer].l == datos[escribir].r + 1);

            if (seSolapan || sonContiguos) {
                if (datos[leer].r > datos[escribir].r) {
                    datos[escribir].r = datos[leer].r; // alarga el extremo derecho
                }
            } else {
                escribir++;             // abre un nuevo intervalo separado
                datos[escribir] = datos[leer];
            }
        }
        tamano = escribir + 1;          // actualiza el tamaño real tras fusionar
    }

    long long totalElementos() const {
        long long total = 0;
        for (int i = 0; i < tamano; i++) {
            total = total + datos[i].longitud();
        }
        return total;
    }
};

class ProgramaLogistico {
private:
    ListaInstrucciones instrucciones;

    bool esLineaVacia(const string& linea) const {
        int len = linea.length();
        for (int i = 0; i < len; i++) {
            char ch = linea[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                return false;
            }
        }
        return true;
    }

public:
    bool cargarDesdeEntrada() {
        string linea;
        while (getline(cin, linea)) {
            if (esLineaVacia(linea)) {
                if (instrucciones.size() > 0) {
                    break;              // una línea vacía termina la lectura
                }
                continue;
            }

            Instruccion inst;
            if (inst.parsear(linea)) {  // ignora líneas que no sigan el formato
                instrucciones.agregar(inst);
            }
        }

        if (instrucciones.size() > 0) {
            return true;
        }
        return false;
    }

    int numInstrucciones() const {
        return instrucciones.size();
    }

    long long ejecutarParte1(long long entrada) const {
        long long acc = entrada;
        for (int i = 0; i < instrucciones.size(); i++) {
            acc = instrucciones.obtener(i).aplicar(acc); // ejecuta de arriba abajo
        }
        return acc;
    }

    // Parte 2: parte de [objetivo, objetivo] y deshace el programa de abajo arriba
    long long resolverParte2(long long objetivo, int& intervalosFinales) const {
        ListaIntervalos actual;         // rangos válidos después de la instrucción i
        ListaIntervalos siguiente;      // rangos válidos antes de la instrucción i
        actual.agregar(Intervalo(objetivo, objetivo));

        for (int i = instrucciones.size() - 1; i >= 0; i--) {
            const Instruccion& inst = instrucciones.obtener(i);
            siguiente.limpiar();

            for (int j = 0; j < actual.size(); j++) {
                const Intervalo& iv = actual.obtener(j);

                // Rama A: sí entró en la instrucción -> deshacemos la operación
                long long nlA, nrA;
                if (inst.getOp() == SUMAR) {        // u + X en [l, r] <=> u en [l - X, r - X]
                    nlA = iv.l - inst.getX();
                    nrA = iv.r - inst.getX();
                } else {                            // X - u en [l, r] <=> u en [X - r, X - l]
                    nlA = inst.getX() - iv.r;
                    nrA = inst.getX() - iv.l;
                }
                inst.recortarPorCondicion(nlA, nrA, true);
                if (nlA <= nrA) {                   // descarta el rango si queda vacío
                    siguiente.agregar(Intervalo(nlA, nrA));
                }

                // Rama B: si había condición, pudo NO cumplirse (pasa sin cambios)
                if (inst.getCond() != NINGUNA) {
                    long long nlB = iv.l;
                    long long nrB = iv.r;
                    inst.recortarPorCondicion(nlB, nrB, false);
                    if (nlB <= nrB) {
                        siguiente.agregar(Intervalo(nlB, nrB));
                    }
                }
            }

            siguiente.ordenarYFusionar();   // une solapes/contiguos y evita duplicados
            actual.intercambiar(siguiente); // avanza a la nueva capa

            if (actual.size() == 0) {
                intervalosFinales = 0;
                return 0;
            }
        }

        intervalosFinales = actual.size();
        return actual.totalElementos();
    }
};

int main() {
    ProgramaLogistico programa;
    if (!programa.cargarDesdeEntrada()) {
        cout << "No se leyeron instrucciones validas." << endl;
        return 0;
    }

    const long long VALOR_OBJETIVO = 2026;

    long long respParte1 = programa.ejecutarParte1(VALOR_OBJETIVO);
    int intervalosFinales = 0;
    long long respParte2 = programa.resolverParte2(VALOR_OBJETIVO, intervalosFinales);

    cout << "Instrucciones cargadas: " << programa.numInstrucciones() << "\n\n";

    cout << "--- PARTE 1 ---\n";
    cout << "Location ID (entrada 2026): " << respParte1 << "\n\n";

    cout << "--- PARTE 2 ---\n";
    cout << "Location IDs que producen 2026: " << respParte2 << "\n";
    cout << "Intervalos disjuntos finales:   " << intervalosFinales << endl;

    return 0;
}
