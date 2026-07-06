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

struct Fenwick {
    int n;
    vector<int> bit; // armazenamos contagens (inteiros pequenos)
    Fenwick(int n = 0) { init(n); }
    void init(int _n) {
        n = _n;
        bit.assign(n + 1, 0);
    }
    inline void update(int idx) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += 1;
    }
    inline int sum(int idx) const {
        int s = 0;
        for (; idx > 0; idx -= idx & -idx) s += bit[idx];
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n = fast_int();
        if (n == EOF || n == 0) break;

        Fenwick fw(n);
        int parity = 0; // 0 = par, 1 = impar
        for (int i = 1; i <= n; ++i) {
            int val = fast_int();
            // número de elementos já lidos = i-1
            // número de elementos <= val entre os já lidos = fw.sum(val)
            // número de elementos > val entre os já lidos = (i-1) - fw.sum(val)
            int greater = (i - 1) - fw.sum(val);
            parity ^= (greater & 1);
            fw.update(val);
        }

        if (parity == 0) printf("Carlos\n");
        else printf("Marcelo\n");
    }
    return 0;
}
