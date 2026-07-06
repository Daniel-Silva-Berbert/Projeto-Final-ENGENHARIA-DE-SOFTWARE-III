#include <iostream>
#include <vector>

using namespace std;

int main() {
    // Otimização extrema de I/O para evitar Time Limit Exceeded (TLE)
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int TC;
    if (!(cin >> TC)) return 0;

    while (TC--) {
        int n;
        cin >> n;

        vector<int> vetor(n + 1);
        for (int i = 1; i <= n; i++) {
            cin >> vetor[i];
        }

        int trocas = 0;
        // vector<bool> é otimizado em C++ para ocupar apenas 1 bit por elemento
        vector<bool> visitado(n + 1, false);

        for (int i = 1; i <= n; i++) {
            // Se o elemento já está no lugar certo ou já foi mapeado em um ciclo anterior
            if (visitado[i] || vetor[i] == i) {
                continue;
            }

            int tamanho_ciclo = 0;
            int j = i;

            // Percorre o ciclo de dependências até voltar ao início
            while (!visitado[j]) {
                visitado[j] = true;
                j = vetor[j]; // O valor atual indica o próximo índice a ser visitado
                tamanho_ciclo++;
            }

            // Matematicamente, um ciclo fechado de tamanho C exige C - 1 trocas para ser resolvido
            if (tamanho_ciclo > 1) {
                trocas += (tamanho_ciclo - 1);
            }
        }

        cout << trocas << "\n";
    }

    return 0;
}