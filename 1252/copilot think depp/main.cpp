#include <bits/stdc++.h>
using namespace std;

struct Item {
    int value;
    int rem;    // remainder modulo (non-negative)
    bool odd;   // true if odd
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, modulo;
    while (scanf("%d %d", &n, &modulo) == 2) {
        printf("%d %d\n", n, modulo);
        if (n == 0 && modulo == 0) break;

        vector<Item> a;
        a.reserve(n);
        for (int i = 0; i < n; ++i) {
            int x;
            scanf("%d", &x);
            int r = x % modulo;
            if (r < 0) r += modulo;                // garante resto não-negativo
            bool odd = (x % 2 != 0);
            a.push_back({x, r, odd});
        }

        sort(a.begin(), a.end(), [](const Item &A, const Item &B) {
            if (A.rem != B.rem) return A.rem < B.rem;      // resto crescente
            if (A.odd != B.odd) return A.odd;              // ímpares antes dos pares
            if (A.odd) return A.value > B.value;           // ímpares: decrescente
            return A.value < B.value;                       // pares: crescente
        });

        for (const auto &it : a) {
            printf("%d\n", it.value);
        }
    }
    return 0;
}
