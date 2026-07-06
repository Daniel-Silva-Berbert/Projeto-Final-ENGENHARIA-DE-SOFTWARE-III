#include <bits/stdc++.h>
using namespace std;

static inline int fast_int() {
    int c = getchar_unlocked();
    while (c < '0' || c > '9') {
        if (c == EOF) return EOF;
        c = getchar_unlocked();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar_unlocked();
    }
    return x;
}

struct BIT2D {
    int nx, ny;
    vector<vector<int>> bit; // valores inteiros (contagens/valores)
    void init(int _nx, int _ny) {
        nx = _nx;
        ny = _ny;
        bit.assign(nx + 1, vector<int>(ny + 1, 0));
    }
    inline void update(int x, int y, int val) {
        for (int i = x; i <= nx; i += (i & -i)) {
            for (int j = y; j <= ny; j += (j & -j)) {
                bit[i][j] += val;
            }
        }
    }
    inline long long sum(int x, int y) const {
        if (x <= 0 || y <= 0) return 0;
        long long s = 0;
        for (int i = x; i > 0; i -= (i & -i)) {
            for (int j = y; j > 0; j -= (j & -j)) {
                s += bit[i][j];
            }
        }
        return s;
    }
    inline long long query_rect(int x1, int y1, int x2, int y2) const {
        // soma inclusiva no retângulo [x1..x2] x [y1..y2]
        return sum(x2, y2) + sum(x1 - 1, y1 - 1) - sum(x1 - 1, y2) - sum(x2, y1 - 1);
    }
};

int main() {
    while (true) {
        int x = fast_int();
        int y = fast_int();
        int z = fast_int();
        if (x == EOF || y == EOF || z == EOF) return 0;
        if (x == 0 && y == 0 && z == 0) break;

        int q = fast_int();
        BIT2D bit;
        // usamos x+1, y+1 para acomodar o deslocamento +1 usado nas operações
        bit.init(x + 1, y + 1);

        for (int i = 0; i < q; ++i) {
            char op;
            // ler próximo caractere não branco
            do { op = getchar_unlocked(); } while (op == '\n' || op == '\r' || op == ' ' || op == '\t');
            if (op == 'A') {
                int a = fast_int();
                int b = fast_int();
                int c = fast_int();
                // deslocamento para 1-based interno
                bit.update(b + 1, c + 1, a);
            } else if (op == 'P') {
                int a = fast_int();
                int b = fast_int();
                int c = fast_int();
                int d = fast_int();
                if (a > c) swap(a, c);
                if (b > d) swap(b, d);
                long long ans = bit.query_rect(a + 1, b + 1, c + 1, d + 1);
                ans *= (long long)z;
                printf("%lld\n", ans);
            } else {
                // caso improvável: caractere inesperado — pular a linha
                // (não deve ocorrer em entradas válidas)
                i--; // repetir iteração
                while (op != '\n' && op != EOF) op = getchar_unlocked();
            }
        }
        printf("\n");
    }
    return 0;
}
