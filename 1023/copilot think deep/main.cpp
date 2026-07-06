#include <bits/stdc++.h>
using namespace std;

static inline int fastInt() {
    int x = 0, c = getchar_unlocked();
    while (c < '0' || c > '9') c = getchar_unlocked();
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar_unlocked();
    }
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    int cidade = 0;
    // vetor fixo para frequências de consumo médio (0..200)
    array<int, 201> freq;
    while (true) {
        // ler n usando fastInt (compatível com getchar_unlocked)
        n = fastInt();
        if (n == 0) break;

        freq.fill(0);
        if (cidade) putchar_unlocked('\n');
        ++cidade;
        printf("Cidade# %d:\n", cidade);

        long long totalConsumo = 0;
        long long populacao = 0;
        int minIdx = 201, maxIdx = -1;

        for (int i = 0; i < n; ++i) {
            int pessoas = fastInt();
            int consumo = fastInt();
            totalConsumo += consumo;
            populacao += pessoas;
            int media = consumo / pessoas;
            freq[media] += pessoas;
            if (media < minIdx) minIdx = media;
            if (media > maxIdx) maxIdx = media;
        }

        bool first = true;
        if (minIdx <= maxIdx) {
            for (int i = minIdx; i <= maxIdx; ++i) {
                if (freq[i] == 0) continue;
                if (!first) putchar_unlocked(' ');
                first = false;
                printf("%d-%d", freq[i], i);
            }
        }
        // ajuste de arredondamento mantido para compatibilidade com saída esperada
        double mediaConsumo = double(totalConsumo) / double(populacao) - 0.004999;
        printf("\nConsumo medio: %.2lf m3.\n", mediaConsumo);
    }
    return 0;
}
