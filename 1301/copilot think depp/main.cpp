#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick() : n(0) {}
    Fenwick(int n_) { init(n_); }
    void init(int n_) { n = n_; bit.assign(n + 1, 0); }
    inline void add(int idx, int val) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += val;
    }
    inline int sumPrefix(int idx) const {
        int s = 0;
        for (; idx > 0; idx -= idx & -idx) s += bit[idx];
        return s;
    }
    inline int rangeSum(int l, int r) const {
        if (r < l) return 0;
        return sumPrefix(r) - sumPrefix(l - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    while (scanf("%d %d", &n, &k) == 2) {
        // inicializa estruturas com tamanho exato
        Fenwick bitZero(n), bitMinus(n);
        bitZero.init(n);
        bitMinus.init(n);
        vector<int> sign(n + 1); // -1, 0, +1

        for (int i = 1; i <= n; ++i) {
            int x;
            scanf("%d", &x);
            if (x > 0) sign[i] = 1;
            else if (x == 0) { sign[i] = 0; bitZero.add(i, 1); }
            else { sign[i] = -1; bitMinus.add(i, 1); }
        }

        while (k--) {
            char op;
            int u, v;
            scanf(" %c %d %d", &op, &u, &v); // espaço para consumir newline
            if (op == 'C') {
                int newSign = (v > 0 ? 1 : (v < 0 ? -1 : 0));
                if (newSign == sign[u]) continue;

                // remove contagem anterior
                if (sign[u] == 0) bitZero.add(u, -1);
                else if (sign[u] == -1) bitMinus.add(u, -1);

                // adiciona nova contagem
                if (newSign == 0) bitZero.add(u, 1);
                else if (newSign == -1) bitMinus.add(u, 1);

                sign[u] = newSign;
            } else { // op == 'P'
                int l = u, r = v;
                int zeros = bitZero.rangeSum(l, r);
                if (zeros > 0) {
                    printf("0");
                } else {
                    int negatives = bitMinus.rangeSum(l, r);
                    if (negatives % 2 == 0) printf("+");
                    else printf("-");
                }
            }
        }
        printf("\n");
    }
    return 0;
}
