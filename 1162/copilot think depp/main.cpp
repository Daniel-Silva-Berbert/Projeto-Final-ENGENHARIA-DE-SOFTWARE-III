#include <bits/stdc++.h>
using namespace std;

// Leitura rápida de inteiros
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

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n = 0) { init(n); }
    void init(int _n) {
        n = _n;
        bit.assign(n + 1, 0);
    }
    inline void update(int idx, int delta = 1) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += delta;
    }
    inline int sum(int idx) const {
        int s = 0;
        for (; idx > 0; idx -= idx & -idx) s += bit[idx];
        return s;
    }
};

int main() {
    int casos = fast_int();
    if (casos == EOF) return 0;

    while (casos--) {
        int n = fast_int();
        vector<int> a;
        a.reserve(n);
        for (int i = 0; i < n; ++i) a.push_back(fast_int());

        // Compressão de coordenadas para garantir índices 1..m
        vector<int> vals = a;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        auto rank_of = [&](int x) {
            return int(lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1;
        };

        Fenwick fw((int)vals.size());
        long long inversoes = 0;

        // Conta inversões em O(n log n): para cada elemento i,
        // número de elementos já vistos maiores que a[i] = i - sum(rank)
        for (int i = 0; i < n; ++i) {
            int r = rank_of(a[i]);
            int menores_ou_iguais = fw.sum(r);      // quantos <= a[i] já vistos
            int ja_vistos = i;
            inversoes += (ja_vistos - menores_ou_iguais);
            fw.update(r, 1);
        }

        printf("Optimal train swapping takes %lld swaps.\n", inversoes);
    }
    return 0;
}
