#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

struct AristaEntrada {
    string u;
    string v;
};

// Busqueda binaria para convertir un ID (string) en su indice (0 .. V-1)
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

// Evita meter la misma arista dos veces (por ejemplo si aparecen 7-8 y 8-7)
bool existeArista(const vector<int>& vecinos, int destino) {
    for (int i = 0; i < (int)vecinos.size(); i++) {
        if (vecinos[i] == destino) return true;
    }
    return false;
}

// Lee lineas con formato "id-vecino1,vecino2,..."
void leerEntrada(istream& in, vector<AristaEntrada>& aristas, vector<string>& todos) {
    string linea;
    while (in >> linea) {
        string u = "";
        int pos = 0;
        while (pos < (int)linea.size() && linea[pos] != '-') {
            u += linea[pos];
            pos++;
        }
        if (pos == (int)linea.size() || u.empty()) continue;

        todos.push_back(u);
        pos++; // saltar el guion '-'

        string v = "";
        for (int i = pos; i <= (int)linea.size(); i++) {
            if (i == (int)linea.size() || linea[i] == ',') {
                if (!v.empty() && u != v) {
                    aristas.push_back({u, v});
                    todos.push_back(v);
                }
                v = "";
            } else {
                v += linea[i];
            }
        }
    }
}

// BFS multifuente desde todos los nodos del borde (grado < 4)
int encontrarCentro(const vector<vector<int>>& adj) {
    int V = (int)adj.size();
    vector<int> dist(V, -1);
    queue<int> q;

    for (int i = 0; i < V; i++) {
        if ((int)adj[i].size() < 4) {
            dist[i] = 0;
            q.push(i);
        }
    }

    while (!q.empty()) {
        int actual = q.front();
        q.pop();

        for (int i = 0; i < (int)adj[actual].size(); i++) {
            int vecino = adj[actual][i];
            if (dist[vecino] == -1) {
                dist[vecino] = dist[actual] + 1;
                q.push(vecino);
            }
        }
    }

    int mejorNodo = 0;
    for (int i = 1; i < V; i++) {
        if (dist[i] > dist[mejorNodo]) {
            mejorNodo = i;
        }
    }
    return mejorNodo;
}

int main(int argc, char* argv[]) {
    vector<AristaEntrada> aristas;
    vector<string> todos;

    if (argc > 1) {
        ifstream f(argv[1]);
        if (!f.is_open()) {
            cerr << "No se pudo abrir " << argv[1] << "\n";
            return 1;
        }
        leerEntrada(f, aristas, todos);
    } else {
        leerEntrada(cin, aristas, todos);
    }

    if (todos.empty()) {
        cerr << "Entrada vacia.\n";
        return 1;
    }

    // Ordenar y quitar IDs repetidos para asignarle a cada luz un indice 0 .. V-1
    sort(todos.begin(), todos.end());
    vector<string> nombres;
    for (int i = 0; i < (int)todos.size(); i++) {
        if (i == 0 || todos[i] != todos[i - 1]) {
            nombres.push_back(todos[i]);
        }
    }

    int V = (int)nombres.size();
    vector<vector<int>> adj(V);

    // Construir lista de adyacencia no dirigida sin duplicados
    for (int i = 0; i < (int)aristas.size(); i++) {
        int u = buscarIndice(nombres, aristas[i].u);
        int v = buscarIndice(nombres, aristas[i].v);
        if (!existeArista(adj[u], v)) adj[u].push_back(v);
        if (!existeArista(adj[v], u)) adj[v].push_back(u);
    }

    int centro = encontrarCentro(adj);
    cout << nombres[centro] << "\n";
    return 0;
}
