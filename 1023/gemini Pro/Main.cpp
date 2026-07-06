#include <iostream>
#include <iomanip>

using namespace std;

// Array global inicializado com zero (atua como Bucket Sort O(1))
int consumismo[201];

int main() {
    // Desativa a sincronização com stdio do C para máxima velocidade de I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, cidade = 0;
    
    while (cin >> n && n != 0) {
        // Zera apenas o necessário para a nova cidade
        for (int i = 0; i <= 200; ++i) {
            consumismo[i] = 0;
        }

        // Controle rigoroso de espaçamento (sem linha extra no final do programa)
        if (cidade > 0) cout << "\n";
        cout << "Cidade# " << ++cidade << ":\n";

        // Uso de long long evita overflow em baterias de testes massivas
        long long total_consumo = 0;
        long long total_pessoas = 0;

        for (int i = 0; i < n; ++i) {
            int pessoas, consumo;
            cin >> pessoas >> consumo;

            total_consumo += consumo;
            total_pessoas += pessoas;
            
            // Agrupamento instantâneo via índice
            consumismo[consumo / pessoas] += pessoas;
        }

        bool primeiro = true;
        for (int i = 0; i <= 200; ++i) {
            if (consumismo[i] > 0) {
                if (!primeiro) cout << " ";
                cout << consumismo[i] << "-" << i;
                primeiro = false;
            }
        }
        cout << "\n";

        // Truque de aritmética inteira para truncar exato na segunda casa decimal
        long long media_truncada = (total_consumo * 100) / total_pessoas;
        
        cout << "Consumo medio: "
             << media_truncada / 100 << "."
             << setfill('0') << setw(2) << media_truncada % 100
             << " m3.\n";
    }

    return 0;
}