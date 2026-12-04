#include <iostream>

using namespace std;

struct Nodo {
    long long id;
    int freq;
    Nodo* siguiente;

    Nodo(long long _id, int _freq) {
        id = _id;
        freq = _freq;
        siguiente = nullptr;
    }
};

class TablaHash {
public:
    static const int CAPACIDAD = 10007;
    Nodo* cubetas[CAPACIDAD];

    TablaHash() {
        for (int i = 0; i < CAPACIDAD; i++) {
            cubetas[i] = nullptr;
        }
    }

    ~TablaHash() {
        for (int i = 0; i < CAPACIDAD; i++) {
            Nodo* actual = cubetas[i];
            while (actual != nullptr) {
                Nodo* borrar = actual;
                actual = actual->siguiente;
                delete borrar;
            }
        }
    }

    int funcionHash(long long clave) {
        int indice = clave % CAPACIDAD;
        if (indice < 0) {
            indice += CAPACIDAD;
        }
        return indice;
    }

    int& operator[](long long clave) {
        int indice = funcionHash(clave);
        Nodo* actual = cubetas[indice];

        while (actual != nullptr) {
            if (actual->id == clave) {
                return actual->freq;
            }
            actual = actual->siguiente;
        }

        Nodo* nuevo = new Nodo(clave, 0);
        nuevo->siguiente = cubetas[indice];
        cubetas[indice] = nuevo;

        return nuevo->freq;
    }
};

int main() {
    TablaHash tabla_frecuencias;

    long long id_actual;

    while (cin >> id_actual) {
        tabla_frecuencias[id_actual]++;
    }

    long long id1 = 0, id2 = 0, id3 = 0;
    int freq1 = -1, freq2 = -1, freq3 = -1;

    for (int i = 0; i < tabla_frecuencias.CAPACIDAD; i++) {
        Nodo* actual = tabla_frecuencias.cubetas[i];

        while (actual != nullptr) {
            long long id = actual->id;
            int freq = actual->freq;

            if (freq > freq1) {
                id3 = id2;   freq3 = freq2;
                id2 = id1;   freq2 = freq1;
                id1 = id;    freq1 = freq;
            } 
            else if (freq > freq2) {
                id3 = id2;   freq3 = freq2;
                id2 = id;    freq2 = freq;
            } 
            else if (freq > freq3) {
                id3 = id;    freq3 = freq;
            }

            actual = actual->siguiente;
        }
    }

    long long resultado = id1 * id2 * id3;

    cout << "Los ID's con la mayor frecuencia son: " << id1 << " con una frecuencia de " << freq1 << " , " << id2 << " con una frecuencia de " << freq2 << " y " << id3 << " con una frecuencia de " << freq3 << "\n"; 
    cout << "Resultado de la multiplicacion de los 3 ID'S son: " << resultado << endl;

    return 0;
}