#include <iostream>
#include <queue>

using namespace std;

int main() {
    // Desativa a sincronização com stdio do C para máxima velocidade de I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    
    // Leitura contínua até encontrar o zero
    while (cin >> n && n != 0) {
        queue<int> cartas;
        
        // Preenche a fila com as cartas de 1 a N
        for (int i = 1; i <= n; i++) {
            cartas.push(i);
        }

        cout << "Discarded cards:";
        bool primeiro = true;
        
        // Executa até sobrar apenas uma carta
        while (cartas.size() >= 2) {
            if (!primeiro) cout << ",";
            cout << " " << cartas.front();
            primeiro = false;
            
            cartas.pop(); // Joga a carta do topo fora
            
            cartas.push(cartas.front()); // Move o novo topo para a base da fila
            cartas.pop(); // Remove a carta da posição antiga
        }

        // Imprime a última carta restante
        cout << "\nRemaining card: " << cartas.front() << "\n";
    }

    return 0;
}