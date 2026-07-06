#include <iostream>
#include <vector>
#include <utility>

using namespace std;

int main() {
    // Desativa a sincronização com stdio do C para máxima velocidade de I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    
    // Leitura limpa e robusta
    while (cin >> n && n != 0) {
        // Vetor indexado de 1 a N
        vector<int> v(n + 1);
        for (int i = 1; i <= n; i++) {
            cin >> v[i];
        }

        int trocas = 0;
        
        for (int i = 1; i <= n; i++) {
            // Enquanto o número não estiver no seu índice correspondente
            while (v[i] != i) {
                // Joga o número diretamente para sua "casa"
                swap(v[i], v[v[i]]);
                trocas++;
            }
        }

        // Se o número de trocas for ímpar, Marcelo vence. Se par, Carlos.
        if (trocas % 2 != 0) {
            cout << "Marcelo\n";
        } else {
            cout << "Carlos\n";
        }
    }

    return 0;
}