#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int ordem;
    while (scanf("%d", &ordem) == 1 && ordem) {
        vector<int> vetor(ordem + 1);
        vector<char> seen(ordem + 1, 0);
        bool valid = true;

        for (int i = 1; i <= ordem; ++i) {
            int x;
            scanf("%d", &x);
            vetor[i] = x;
            if (x < 1 || x > ordem || seen[x]) valid = false;
            else seen[x] = 1;
        }

        if (!valid) {
            printf("No solution\n");
            continue;
        }

        // pos[value] = current index of value in vetor (1-based)
        vector<int> pos(ordem + 1);
        for (int i = 1; i <= ordem; ++i) pos[vetor[i]] = i;

        vector<int> trocas;
        trocas.reserve(ordem * 2); // reserva aproximada

        // Para cada valor i, trazê-lo para a posição i usando trocas adjacentes
        for (int i = 1; i <= ordem; ++i) {
            int idx = pos[i];
            while (idx > i) {
                int k = idx - 1; // posição onde ocorre a troca (conforme código original)
                // trocar vetor[k] e vetor[k+1]
                int val_left = vetor[k];
                int val_right = vetor[k + 1];

                swap(vetor[k], vetor[k + 1]);

                // atualizar posições no mapeamento
                pos[val_left] = k + 1;
                pos[val_right] = k;

                trocas.push_back(k);
                --idx;
            }
        }

        printf("%d", (int)trocas.size());
        for (int v : trocas) printf(" %d", v);
        printf("\n");
    }
    return 0;
}
