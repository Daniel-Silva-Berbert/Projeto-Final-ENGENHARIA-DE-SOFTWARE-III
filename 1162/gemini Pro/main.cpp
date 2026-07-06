#include <iostream>
#include <vector>

using namespace std;

// Extrai o bit menos significativo para navegar na BIT
inline int LSOne(int S) {
    return S & (-S);
}

// Atualiza a BIT informando que o elemento 'x' foi encontrado
void update(vector<int>& bit, int n, int x) {
    for (; x <= n; x += LSOne(x)) {
        bit[x]++;
    }
}

// Retorna a quantidade de elementos menores ou iguais a 'x' já inseridos
int query(const vector<int>& bit, int x) {
    int sum = 0;
    for (; x > 0; x -= LSOne(x)) {
        sum += bit[x];
    }
    return sum;
}

int main() {
    // Desativa a sincronização com stdio do C para máxima velocidade de I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int casos;
    if (!(cin >> casos)) return 0;

    while (casos--) {
        int n;
        cin >> n;

        // BIT de tamanho n + 1 inicializada com zeros
        vector<int> bit(n + 1, 0);
        int inversoes = 0;

        for (int i = 0; i < n; ++i) {
            int davez;
            cin >> davez;
            
            // Os números maiores que 'davez' já lidos formam inversões com 'davez'.
            // Total lido até agora (i) menos os que são <= davez (query).
            inversoes += i - query(bit, davez);
            
            // Adiciona o elemento atual na BIT
            update(bit, n, davez);
        }

        cout << "Optimal train swapping takes " << inversoes << " swaps.\n";
    }

    return 0;
}