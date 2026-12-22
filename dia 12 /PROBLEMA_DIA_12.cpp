#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

const long long INF = 1000000000000000000LL;
const int MAX_ROOMS = 256;

// Lados: 0 = Norte, 1 = Sur, 2 = Oeste, 3 = Este
const int dr[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};

struct Port {
    int side;
    long long pos;
};

struct PuertaBase {
    int side;
    int pos;
    int r;
    int c;
};

struct Celda {
    int r;
    int c;
};

struct Arista {
    int destino;
    long long peso;
};

struct NodoPQ {
    long long dist;
    int nodo;
    // Invertimos '<' para que priority_queue saque primero la menor distancia
    bool operator<(const NodoPQ& otro) const {
        return dist > otro.dist;
    }
};

struct PuertoExt {
    int nodo;
    Port p;
};

struct Room {
    vector<string> rec;
    vector<string> mun;
};

struct RoomDP {
    vector<Port> ports; // guardado en orden por (side, pos)
    vector<vector<long long>> dist;
};

struct Grafo {
    int numNodos;
    vector<vector<Arista>> adj;
    vector<PuertoExt> exteriores;
};

int ladoOpuesto(int lado) {
    if (lado == 0) return 1; // Norte <-> Sur
    if (lado == 1) return 0;
    if (lado == 2) return 3; // Oeste <-> Este
    return 2;
}

// Busqueda binaria sobre ports (que siempre esta ordenado por lado y posicion)
int buscarPuerto(const RoomDP& sala, int lado, long long pos) {
    int izq = 0;
    int der = (int)sala.ports.size() - 1;
    while (izq <= der) {
        int med = (izq + der) / 2;
        if (sala.ports[med].side == lado && sala.ports[med].pos == pos) {
            return med;
        }
        if (sala.ports[med].side < lado ||
            (sala.ports[med].side == lado && sala.ports[med].pos < pos)) {
            izq = med + 1;
        } else {
            der = med - 1;
        }
    }
    return -1;
}

// Lee bloques del tipo: Room "X": <S filas recursivas> <S filas mundanas>
void parseInput(istream& in, vector<Room>& rooms, vector<bool>& existe, int& S) {
    string tok;
    while (in >> tok) {
        if (tok != "Room") continue;

        string nombre, fila;
        if (!(in >> nombre >> fila) || nombre.size() < 2) break;

        unsigned char id = (unsigned char)nombre[1];
        S = (int)fila.size();

        Room r;
        r.rec.push_back(fila);
        for (int i = 1; i < S; i++) {
            in >> fila;
            r.rec.push_back(fila);
        }
        for (int i = 0; i < S; i++) {
            in >> fila;
            r.mun.push_back(fila);
        }

        rooms[id] = r;
        existe[id] = true;
    }
}

// Caso base (nivel 0, modo mundano): BFS entre las puertas de la cuadricula S x S
RoomDP baseDP(const vector<string>& grid) {
    int S = (int)grid.size();
    vector<PuertaBase> raw;

    // Anadir puertas ordenadas por lado (0=N, 1=S, 2=O, 3=E) y posicion
    for (int i = 0; i < S; i++) {
        if (grid[0][i] == '.') raw.push_back({0, i, 0, i});
    }
    for (int i = 0; i < S; i++) {
        if (grid[S - 1][i] == '.') raw.push_back({1, i, S - 1, i});
    }
    for (int i = 0; i < S; i++) {
        if (grid[i][0] == '.') raw.push_back({2, i, i, 0});
    }
    for (int i = 0; i < S; i++) {
        if (grid[i][S - 1] == '.') raw.push_back({3, i, i, S - 1});
    }

    int P = (int)raw.size();
    vector<vector<long long>> d(P, vector<long long>(P, INF));
    vector<vector<int>> bfs(S, vector<int>(S, -1));

    for (int s = 0; s < P; s++) {
        for (int i = 0; i < S; i++) {
            for (int j = 0; j < S; j++) {
                bfs[i][j] = -1;
            }
        }

        queue<Celda> q;
        bfs[raw[s].r][raw[s].c] = 0;
        q.push({raw[s].r, raw[s].c});

        while (!q.empty()) {
            Celda act = q.front();
            q.pop();
            for (int k = 0; k < 4; k++) {
                int nr = act.r + dr[k];
                int nc = act.c + dc[k];
                if (nr >= 0 && nr < S && nc >= 0 && nc < S &&
                    grid[nr][nc] == '.' && bfs[nr][nc] == -1) {
                    bfs[nr][nc] = bfs[act.r][act.c] + 1;
                    q.push({nr, nc});
                }
            }
        }

        for (int t = 0; t < P; t++) {
            int distST = bfs[raw[t].r][raw[t].c];
            if (distST != -1) {
                d[s][t] = distST;
            }
        }
    }

    // Podar puertas que no alcanzan a ninguna otra puerta distinta
    vector<int> utiles;
    for (int s = 0; s < P; s++) {
        bool sirve = false;
        for (int t = 0; t < P; t++) {
            if (s != t && d[s][t] < INF) {
                sirve = true;
                break;
            }
        }
        if (sirve) {
            utiles.push_back(s);
        }
    }

    RoomDP res;
    int M = (int)utiles.size();
    res.dist.assign(M, vector<long long>(M, INF));
    for (int i = 0; i < M; i++) {
        PuertaBase p = raw[utiles[i]];
        res.ports.push_back({p.side, p.pos});
        for (int j = 0; j < M; j++) {
            res.dist[i][j] = d[utiles[i]][utiles[j]];
        }
    }
    return res;
}

vector<long long> dijkstra(const Grafo& g, const vector<int>& origenes) {
    vector<long long> dist(g.numNodos, INF);
    priority_queue<NodoPQ> pq;

    for (int i = 0; i < (int)origenes.size(); i++) {
        int s = origenes[i];
        dist[s] = 0;
        pq.push({0, s});
    }

    while (!pq.empty()) {
        NodoPQ act = pq.top();
        pq.pop();
        if (act.dist > dist[act.nodo]) continue;

        for (int i = 0; i < (int)g.adj[act.nodo].size(); i++) {
            Arista e = g.adj[act.nodo][i];
            if (act.dist + e.peso < dist[e.destino]) {
                dist[e.destino] = act.dist + e.peso;
                pq.push({dist[e.destino], e.destino});
            }
        }
    }
    return dist;
}

// Construye el grafo de sub-salas de nivel k-1 usando la tabla 'prev'
Grafo construirGrafo(const vector<string>& tmpl, const vector<RoomDP>& prev, long long subSize) {
    int S = (int)tmpl.size();
    Grafo g;
    g.numNodos = 0;

    vector<vector<vector<int>>> id(S, vector<vector<int>>(S));

    for (int i = 0; i < S; i++) {
        for (int j = 0; j < S; j++) {
            unsigned char c = (unsigned char)tmpl[i][j];
            int numPuertos = (int)prev[c].ports.size();
            id[i][j].resize(numPuertos);
            for (int u = 0; u < numPuertos; u++) {
                id[i][j][u] = g.numNodos;
                g.numNodos++;
            }
        }
    }

    // Recoger puertas exteriores ordenadas por lado y posicion
    for (int lado = 0; lado < 4; lado++) {
        for (int t = 0; t < S; t++) {
            int i = 0;
            int j = 0;
            if (lado == 0)      { i = 0;     j = t; }     // Norte
            else if (lado == 1) { i = S - 1; j = t; }     // Sur
            else if (lado == 2) { i = t;     j = 0; }     // Oeste
            else                { i = t;     j = S - 1; } // Este

            unsigned char c = (unsigned char)tmpl[i][j];
            for (int u = 0; u < (int)prev[c].ports.size(); u++) {
                Port p = prev[c].ports[u];
                if (p.side == lado) {
                    long long posGlobal = (long long)t * subSize + p.pos;
                    g.exteriores.push_back({id[i][j][u], {lado, posGlobal}});
                }
            }
        }
    }

    g.adj.resize(g.numNodos);

    for (int i = 0; i < S; i++) {
        for (int j = 0; j < S; j++) {
            unsigned char c = (unsigned char)tmpl[i][j];
            int m = (int)prev[c].ports.size();

            for (int a = 0; a < m; a++) {
                int u = id[i][j][a];
                // Aristas internas (distancias ya calculadas en prev)
                for (int b = a + 1; b < m; b++) {
                    long long peso = prev[c].dist[a][b];
                    if (peso < INF) {
                        int v = id[i][j][b];
                        g.adj[u].push_back({v, peso});
                        g.adj[v].push_back({u, peso});
                    }
                }

                // Aristas de cruce (peso 1) hacia Sur o Este para no duplicarlas
                Port p = prev[c].ports[a];
                if (p.side == 1 || p.side == 3) {
                    int ni = i + dr[p.side];
                    int nj = j + dc[p.side];
                    if (ni < S && nj < S) {
                        unsigned char cv = (unsigned char)tmpl[ni][nj];
                        int idxVecino = buscarPuerto(prev[cv], ladoOpuesto(p.side), p.pos);
                        if (idxVecino != -1) {
                            int v = id[ni][nj][idxVecino];
                            g.adj[u].push_back({v, 1});
                            g.adj[v].push_back({u, 1});
                        }
                    }
                }
            }
        }
    }

    return g;
}

// Transicion de PD para niveles intermedios (1 <= k < K)
RoomDP calcularSala(const vector<string>& tmpl, const vector<RoomDP>& prev, long long subSize) {
    Grafo g = construirGrafo(tmpl, prev, subSize);

    // Agrupar en componentes conexas para podar puertas exteriores aisladas
    vector<int> comp(g.numNodos, -1);
    vector<int> cantidadEnComp;

    for (int i = 0; i < (int)g.exteriores.size(); i++) {
        int inicio = g.exteriores[i].nodo;
        if (comp[inicio] != -1) continue;

        int cid = (int)cantidadEnComp.size();
        cantidadEnComp.push_back(0);

        queue<int> q;
        comp[inicio] = cid;
        q.push(inicio);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int k = 0; k < (int)g.adj[u].size(); k++) {
                int v = g.adj[u][k].destino;
                if (comp[v] == -1) {
                    comp[v] = cid;
                    q.push(v);
                }
            }
        }
    }

    for (int i = 0; i < (int)g.exteriores.size(); i++) {
        cantidadEnComp[comp[g.exteriores[i].nodo]]++;
    }

    RoomDP res;
    vector<int> nodosUtiles;
    for (int i = 0; i < (int)g.exteriores.size(); i++) {
        int nodo = g.exteriores[i].nodo;
        if (cantidadEnComp[comp[nodo]] >= 2) {
            res.ports.push_back(g.exteriores[i].p);
            nodosUtiles.push_back(nodo);
        }
    }

    int M = (int)nodosUtiles.size();
    res.dist.assign(M, vector<long long>(M, INF));
    for (int i = 0; i < M; i++) {
        vector<int> origen;
        origen.push_back(nodosUtiles[i]);
        vector<long long> dist = dijkstra(g, origen);
        for (int j = i; j < M; j++) {
            res.dist[i][j] = dist[nodosUtiles[j]];
            res.dist[j][i] = dist[nodosUtiles[j]];
        }
    }
    return res;
}

// Nivel final K: minima distancia desde cualquier puerta Oeste a cualquier puerta Este
long long calcularDistanciaFinal(const vector<string>& tmpl, const vector<RoomDP>& prev, long long subSize) {
    Grafo g = construirGrafo(tmpl, prev, subSize);

    vector<int> oeste;
    for (int i = 0; i < (int)g.exteriores.size(); i++) {
        if (g.exteriores[i].p.side == 2) {
            oeste.push_back(g.exteriores[i].nodo);
        }
    }

    vector<long long> dist = dijkstra(g, oeste);

    long long mejor = INF;
    for (int i = 0; i < (int)g.exteriores.size(); i++) {
        if (g.exteriores[i].p.side == 3) {
            long long d = dist[g.exteriores[i].nodo];
            if (d < mejor) {
                mejor = d;
            }
        }
    }
    return mejor;
}

long long solve(const vector<Room>& rooms, int S, int exp, char start) {
    int K = exp + 1;

    // Marcar solo los tipos de sala necesarios en cada nivel
    vector<vector<bool>> need(K + 1, vector<bool>(MAX_ROOMS, false));
    need[K][(unsigned char)start] = true;
    for (int k = K; k >= 1; k--) {
        for (int c = 0; c < MAX_ROOMS; c++) {
            if (!need[k][c]) continue;
            for (int i = 0; i < S; i++) {
                for (int j = 0; j < S; j++) {
                    need[k - 1][(unsigned char)rooms[c].rec[i][j]] = true;
                }
            }
        }
    }

    // Nivel 0 (modo mundano)
    vector<RoomDP> dpPrev(MAX_ROOMS);
    for (int c = 0; c < MAX_ROOMS; c++) {
        if (need[0][c]) {
            dpPrev[c] = baseDP(rooms[c].mun);
        }
    }

    // Niveles 1 .. K-1 (manteniendo solo 2 capas de la tabla de PD)
    long long subSize = S;
    for (int k = 1; k < K; k++) {
        vector<RoomDP> dpCurr(MAX_ROOMS);
        for (int c = 0; c < MAX_ROOMS; c++) {
            if (need[k][c]) {
                dpCurr[c] = calcularSala(rooms[c].rec, dpPrev, subSize);
            }
        }
        dpPrev = dpCurr;
        subSize = subSize * S;
    }

    return calcularDistanciaFinal(rooms[(unsigned char)start].rec, dpPrev, subSize);
}

int main(int argc, char* argv[]) {
    int S = 0;
    int exp = 8;
    char start = 'T';

    if (argc > 2) exp = stoi(argv[2]);
    if (argc > 3) start = argv[3][0];

    vector<Room> rooms(MAX_ROOMS);
    vector<bool> existe(MAX_ROOMS, false);

    if (argc > 1) {
        ifstream f(argv[1]);
        if (!f.is_open()) {
            cerr << "No se pudo abrir " << argv[1] << "\n";
            return 1;
        }
        parseInput(f, rooms, existe, S);
    } else {
        parseInput(cin, rooms, existe, S);
    }

    if (S == 0 || !existe[(unsigned char)start]) {
        cerr << "Entrada invalida o sala inicial no encontrada.\n";
        return 1;
    }

    long long ans = solve(rooms, S, exp, start);
    if (ans >= INF) {
        cerr << "Sin camino.\n";
        return 1;
    }

    cout << ans << "\n";
    return 0;
}
