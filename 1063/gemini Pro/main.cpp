#include <iostream>
#include <vector>
#include <stack>

using namespace std;

int main() {
    // Desativa a sincronização com stdio do C para máxima velocidade de I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    
    while (cin >> n && n != 0) {
        vector<char> entrada(n);
        vector<char> saida(n);

        for (int i = 0; i < n; i++) cin >> entrada[i];
        for (int i = 0; i < n; i++) cin >> saida[i];

        stack<char> pilha;
        int j = 0; // Ponteiro para iterar sobre o vetor de entrada
        bool possivel = true;

        for (int i = 0; i < n; i++) {
            // Empilha enquanto a pilha estiver vazia ou o topo não for a saída desejada
            while (j < n && (pilha.empty() || pilha.top() != saida[i])) {
                pilha.push(entrada[j++]);
                cout << "I";
            }

            // Se o topo for o elemento esperado, desempilha
            if (!pilha.empty() && pilha.top() == saida[i]) {
                pilha.pop();
                cout << "R";
            } else {
                // Se esgotamos a entrada e o topo não bate, a sequência é impossível
                possivel = false;
                break;
            }
        }

        if (!possivel) {
            cout << " Impossible";
        }
        cout << "\n";
    }

    return 0;
}