#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int MAXN = 100105;
int zero[MAXN], menos[MAXN], vetor[MAXN];
int n, k;

// Operação Bitwise para obter o bit menos significativo (LSB)
inline int LSOne(int S) {
    return S & (-S);
}

// O limite superior mudou de MAXN para 'n' (tamanho real do teste atual)
void updatezero(int pos, int val) {
    while (pos <= n) {
        zero[pos] += val;
        pos += LSOne(pos);
    }
}

void updateminus(int pos, int val) {
    while (pos <= n) {
        menos[pos] += val;
        pos += LSOne(pos);
    }
}

int somazero(int pos) {
    int resultado = 0;
    while (pos > 0) {
        resultado += zero[pos];
        pos -= LSOne(pos);
    }
    return resultado;
}

int somamenos(int pos) {
    int resultado = 0;
    while (pos > 0) {
        resultado += menos[pos];
        pos -= LSOne(pos);
    }
    return resultado;
}

int main() {
    // Otimização extrema de I/O para evitar Time Limit Exceeded (TLE)
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    while (cin >> n >> k) {
        // OTIMIZAÇÃO CRÍTICA: Limpa apenas o espaço usado no caso corrente O(N)
        // O memset original limpava MAXN (100100) elementos TODA VEZ, gerando TLE
        for (int i = 0; i <= n; i++) {
            zero[i] = 0;
            menos[i] = 0;
        }

        for (int i = 1; i <= n; i++) {
            int davez;
            cin >> davez;
            if (davez > 0) {
                vetor[i] = 1;
            } else if (davez == 0) {
                vetor[i] = 0;
                updatezero(i, 1);
            } else {
                vetor[i] = -1;
                updateminus(i, 1);
            }
        }

        // Agrupa as saídas em uma string para imprimir de uma única vez
        string resposta_caso = "";
        resposta_caso.reserve(k);

        while (k--) {
            char op;
            int u, v;
            cin >> op >> u >> v;

            if (op == 'C') {
                // Simplifica a normalização do novo valor
                if (v > 0) v = 1;
                else if (v < 0) v = -1;
                else v = 0;

                if (vetor[u] == v) continue;

                // 1. Remove o estado antigo das estruturas correspondentes
                if (vetor[u] == 0)       updatezero(u, -1);
                else if (vetor[u] == -1) updateminus(u, -1);

                // 2. Insere o novo estado mapeado
                if (v == 0)        updatezero(u, 1);
                else if (v == -1)  updateminus(u, 1);

                vetor[u] = v;
            } else {
                // Consulta de intervalo: (v) - (u - 1)
                int nulos = somazero(v) - somazero(u - 1);
                if (nulos > 0) {
                    resposta_caso += '0';
                } else {
                    int negativos = somamenos(v) - somamenos(u - 1);
                    if (negativos % 2 == 0) {
                        resposta_caso += '+';
                    } else {
                        resposta_caso += '-';
                    }
                }
            }
        }
        cout << resposta_caso << "\n";
    }
    return 0;
}