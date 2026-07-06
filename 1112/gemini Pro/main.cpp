#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Macro inline para extrair o bit menos significativo de forma rápida
inline int LSOne(int S) {
    return S & (-S);
}

const int MAXN = 1010;
// Proteção contra overflow: matriz do tipo long long
long long bit[MAXN][MAXN];

// Variáveis globais para delimitar a fronteira de atualização da árvore atual
int limit_x, limit_y;

void update(int x, int y, long long val) {
    // Atualiza estritamente até o limite do caso de teste, não até MAXN
    for (; x <= limit_x; x += LSOne(x)) {
        for (int ty = y; ty <= limit_y; ty += LSOne(ty)) {
            bit[x][ty] += val;
        }
    }
}

long long sum(int x, int y) {
    long long answer = 0;
    for (; x > 0; x -= LSOne(x)) {
        for (int ty = y; ty > 0; ty -= LSOne(ty)) {
            answer += bit[x][ty];
        }
    }
    return answer;
}

long long query(int x1, int y1, int x2, int y2) {
    if (x1 > x2) swap(x1, x2);
    if (y1 > y2) swap(y1, y2);
    return sum(x2, y2) + sum(x1 - 1, y1 - 1) - sum(x1 - 1, y2) - sum(x2, y1 - 1);
}

int main() {
    // Desativa a sincronização com stdio do C para máxima velocidade de I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int x, y;
    long long z;

    while (cin >> x >> y >> z && (x != 0 || y != 0 || z != 0)) {
        // Limites estendidos em 1 devido à conversão para coordenadas 1-based
        limit_x = x + 1;
        limit_y = y + 1;

        // Limpeza segura da matriz estritamente no espaço utilizado
        for (int i = 0; i <= limit_x; i++) {
            for (int j = 0; j <= limit_y; j++) {
                bit[i][j] = 0;
            }
        }

        int q;
        cin >> q;

        while (q--) {
            char op;
            // cin ignora espaços em branco e quebras de linha automaticamente
            cin >> op;

            if (op == 'A') {
                long long a;
                int b, c;
                cin >> a >> b >> c;
                update(b + 1, c + 1, a);
            } 
            else if (op == 'P') {
                int a, b, c, d;
                cin >> a >> b >> c >> d;
                cout << z * query(a + 1, b + 1, c + 1, d + 1) << "\n";
            }
        }
        cout << "\n";
    }

    return 0;
}