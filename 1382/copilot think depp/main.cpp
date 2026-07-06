#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int TC;
    if (!(cin >> TC)) return 0;
    while (TC--) {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        vector<int> pos(n + 1, 0); // pos[value] = index where value currently is (1-based)

        for (int i = 1; i <= n; ++i) {
            cin >> a[i];
            if (a[i] >= 1 && a[i] <= n) pos[a[i]] = i;
            else pos[a[i]] = 0; // caso inválido, mas mantemos para evitar UB
        }

        int swaps = 0;
        for (int i = 1; i <= n; ++i) {
            if (a[i] == i) continue;
            ++swaps;

            int idx = pos[i];        // índice onde o valor i está atualmente
            int val_at_i = a[i];     // valor que está na posição i

            // coloca i na posição i e atualiza mapeamentos
            a[idx] = val_at_i;
            a[i] = i;
            pos[val_at_i] = idx;
            pos[i] = i;
        }

        cout << swaps << '\n';
    }
    return 0;
}
