#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Utilizar o modulo global evita a necessidade de alocar memória 
// para lambdas complexos ou functors no C++ padrão, mantendo alta performance.
int modulo;

// Função de comparação altamente otimizada
bool comp(int a, int b) {
    int mod_a = a % modulo;
    int mod_b = b % modulo;

    // 1. Desempate primário: ordem crescente do módulo
    if (mod_a != mod_b) {
        return mod_a < mod_b;
    }

    // Otimização Bitwise: 'x & 1' avalia paridade muito mais rápido que 'x % 2 != 0'
    // E lida perfeitamente com números negativos no padrão complemento de dois.
    bool impar_a = a & 1;
    bool impar_b = b & 1;

    // 2. Ímpares têm precedência sobre os pares
    if (impar_a != impar_b) {
        return impar_a; // Se a for ímpar (true), ele vem antes. Senão, b vem antes.
    }

    // 3. Desempate entre dois ímpares: ordem decrescente de valor
    if (impar_a) {
        return a > b;
    }
    
    // 4. Desempate entre dois pares: ordem crescente de valor
    return a < b;
}

int main() {
    // Desacopla as streams de C/C++ para I/O de altíssima performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    while (cin >> n >> modulo) {
        cout << n << " " << modulo << "\n";
        
        if (n == 0 && modulo == 0) {
            break;
        }

        // Vetor redimensionado exato para N, evitando o uso de array global engessado
        vector<int> vetor(n);
        for (int i = 0; i < n; i++) {
            cin >> vetor[i];
        }

        // Ordenação O(N log N)
        sort(vetor.begin(), vetor.end(), comp);

        for (int i = 0; i < n; i++) {
            cout << vetor[i] << "\n";
        }
    }

    return 0;
}