#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Estrutura simples para armazenar o caractere e sua frequência
struct CharFreq {
    int ascii;
    int freq;
};

// Função de comparação personalizada
// 1. Menor frequência primeiro (crescente)
// 2. Em caso de empate, maior valor ASCII primeiro (decrescente)
bool compara(const CharFreq& a, const CharFreq& b) {
    if (a.freq == b.freq) {
        return a.ascii > b.ascii;
    }
    return a.freq < b.freq;
}

int main() {
    // Otimização de I/O exigida para alta performance no Beecrowd
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string s;
    bool first = true;

    while (getline(cin, s)) {
        // Controle de quebra de linha entre os casos de teste
        if (!first) {
            cout << '\n';
        }
        first = false;

        // Array local para garantir reinicialização rápida e em cache
        int frequencia[256] = {0};

        // Range-based for loop: mais rápido que acessar s.size() repetidamente
        // O cast para unsigned char evita erros com caracteres ASCII estendidos
        for (char c : s) {
            frequencia[static_cast<unsigned char>(c)]++;
        }

        // Vetor pré-alocado para evitar realocações de memória dinâmicas
        vector<CharFreq> resultados;
        resultados.reserve(256);

        // Coleta apenas os caracteres que apareceram na string
        for (int i = 0; i < 256; i++) {
            if (frequencia[i] > 0) {
                resultados.push_back({i, frequencia[i]});
            }
        }

        // Ordenação eficiente (Timsort/Introsort no C++ moderno)
        sort(resultados.begin(), resultados.end(), compara);

        // Impressão direta
        for (const auto& r : resultados) {
            cout << r.ascii << " " << r.freq << '\n';
        }
    }

    return 0;
}