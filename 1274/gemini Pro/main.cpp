#include <iostream>
#include <vector>

using namespace std;

int main() {
    // Otimização de I/O para alta performance no Beecrowd
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int ordem;
    while (cin >> ordem && ordem != 0) {
        vector<int> vetor(ordem + 1);
        vector<bool> visto(ordem + 1, false);
        bool eh_valido = true;

        for (int i = 1; i <= ordem; i++) {
            cin >> vetor[i];
            // Verifica se o número está no intervalo válido e se ainda não foi visto
            if (vetor[i] >= 1 && vetor[i] <= ordem && !visto[vetor[i]]) {
                visto[vetor[i]] = true;
            } else {
                eh_valido = false;
            }
        }

        if (!eh_valido) {
            cout << "No solution\n";
            continue;
        }

        vector<int> trocas;
        // Reserva de memória para evitar realocações: o número máximo de 
        // trocas adjacentes (pior caso) de um array N é N*(N-1)/2. 
        // Para N = 60, isso resulta em 1770.
        trocas.reserve(1800); 

        for (int i = 1; i <= ordem; i++) {
            int indice = -1;
            
            // Busca linear otimizada com break
            for (int j = i; j <= ordem; j++) {
                if (vetor[j] == i) {
                    indice = j;
                    break; // Interrompe a busca assim que encontra o elemento
                }
            }

            for (int k = indice - 1; k >= i; k--) {
                swap(vetor[k + 1], vetor[k]);
                trocas.push_back(k);
            }
        }

        cout << trocas.size();
        for (int i = 0; i < trocas.size(); i++) {
            cout << " " << trocas[i];
        }
        cout << "\n";
    }

    return 0;
}