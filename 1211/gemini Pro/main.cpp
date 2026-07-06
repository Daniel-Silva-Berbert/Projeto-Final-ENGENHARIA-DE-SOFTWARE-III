#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    // Desativa a sincronização com stdio do C para máxima velocidade de I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    
    // Leitura contínua até o EOF
    while (cin >> n) {
        vector<string> lista;
        
        // Otimização crucial: reserva o espaço de memória antecipadamente
        // Previne que o vetor realoque memória repetidas vezes durante o push_back
        lista.reserve(n);
        
        for (int i = 0; i < n; i++) {
            string davez;
            cin >> davez;
            // move() "rouba" os dados da variável temporária para o vetor
            // eliminando o tempo de cópia da string
            lista.push_back(move(davez));
        }

        // Ordenação lexicográfica (alfabética) 
        // Agrupa os prefixos semelhantes lado a lado
        sort(lista.begin(), lista.end());

        int economia = 0;
        
        for (int i = 1; i < n; i++) {
            // Limite seguro para evitar leitura de memória não alocada
            int limit = min(lista[i].size(), lista[i - 1].size());
            
            for (int j = 0; j < limit; j++) {
                if (lista[i][j] == lista[i - 1][j]) {
                    economia++;
                } else {
                    // Assim que os caracteres divergirem, paramos a contagem
                    break;
                }
            }
        }

        cout << economia << '\n';
    }

    return 0;
}