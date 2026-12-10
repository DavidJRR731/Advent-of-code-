#include <iostream>
#include <string>
#include <cmath>

using namespace std;

long long calcularPaso(long long extra) {
    long double discriminante = 1.0L + 8.0L * static_cast<long double>(extra);
    long long n = static_cast<long long>((sqrtl(discriminante) - 1.0L) / 2.0L);

    while ((n * (n + 1)) / 2 < extra) {
        n++;
    }
    while (n > 1 && ((n - 1) * n) / 2 >= extra) {
        n--;
    }

    return n;
}

char obtenerCaracter(long long pos, const string& seed, long long L0) {
    if (pos <= L0) {
        return seed[pos - 1];
    }

    long long extra = pos - L0;
    long long N = calcularPaso(extra);

    long long inicio_bloque = L0 + ((N - 1) * N) / 2 + 1;
    long long offset = pos - inicio_bloque;
    long long pos_anterior = (2 * N - 1) - offset;

    return obtenerCaracter(pos_anterior, seed, L0);
}

int main() {
    string seed;
    long long password_start = 0;
    long long password_length = 0;

    bool tiene_seed = false;
    bool tiene_start = false;
    bool tiene_length = false;

    string token;
    while (cin >> token) {
        if (token == "Seed:") {
            cin >> seed;
            tiene_seed = true;
        } else if (token == "start:") {
            cin >> password_start;
            tiene_start = true;
        } else if (token == "length:") {
            cin >> password_length;
            tiene_length = true;
        }

        if (tiene_seed && tiene_start && tiene_length) {
            break;
        }
    }

    long long L0 = static_cast<long long>(seed.size());

    // --- PARTE 1 ---
    string pass_parte1 = "";
    for (long long i = 0; i < password_length; i++) {
        pass_parte1 += obtenerCaracter(password_start + i, seed, L0);
    }

    // --- PARTE 2 ---
    const long long DESPLAZAMIENTO_P2 = 100000000000000LL;
    long long start_parte2 = password_start + DESPLAZAMIENTO_P2;
    string pass_parte2 = "";

    for (long long i = 0; i < password_length; i++) {
        pass_parte2 += obtenerCaracter(start_parte2 + i, seed, L0);
    }

    
    cout << "--- PARTE 1 ---\n" << "Contrasena: " << pass_parte1 << "\n\n";

    
    cout << "--- PARTE 2 ---\n" << "Contrasena: " << pass_parte2 << endl;

    return 0;
}
