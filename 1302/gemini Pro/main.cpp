#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Estrutura para agrupar as informações e melhorar a localidade de cache (Data Locality)
struct Time {
    int id;
    int pontos;
    double marcado;
    double recebido;
    double average; // Média pré-calculada
};

// Função de comparação limpa, sem divisões em tempo real ou efeitos colaterais
bool compara(const Time& a, const Time& b) {
    if (a.pontos != b.pontos) {
        return a.pontos > b.pontos;
    }
    if (a.average != b.average) {
        return a.average > b.average;
    }
    if (a.marcado != b.marcado) {
        return a.marcado > b.marcado;
    }
    // Desempate final: ordem crescente pelo ID (id de inscrição)
    return a.id < b.id;
}

int main() {
    // Desacopla as streams de C/C++ para I/O de altíssima performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int casos;
    int count = 1;
    bool primeiro = true;

    while (cin >> casos && casos != 0) {
        if (!primeiro) {
            cout << "\n";
        }
        primeiro = false;

        // Uso de vector redimensionado para o tamanho exato evita sobra de lixo de memória
        vector<Time> times(casos + 1);
        for (int i = 1; i <= casos; i++) {
            times[i] = {i, 0, 0.0, 0.0, 0.0};
        }

        // O número de jogos em um campeonato de pontos corridos é N * (N - 1) / 2
        // Calculamos isso apenas uma vez fora do laço
        int total_jogos = (casos * (casos - 1)) / 2;
        
        for (int i = 0; i < total_jogos; i++) {
            int davez1, davez2;
            double pont1, pont2;
            cin >> davez1 >> pont1 >> davez2 >> pont2;

            if (pont1 > pont2) {
                times[davez1].pontos += 2;
                times[davez2].pontos += 1;
            } else {
                times[davez1].pontos += 1;
                times[davez2].pontos += 2;
            }

            times[davez1].marcado += pont1;
            times[davez1].recebido += pont2;
            times[davez2].marcado += pont2;
            times[davez2].recebido += pont1;
        }

        // PRÉ-PROCESSAMENTO: Trata as divisões por zero e calcula o average 
        // em tempo O(N) antes da ordenação.
        for (int i = 1; i <= casos; i++) {
            if (times[i].recebido == 0.0) {
                times[i].recebido = 1.0;
            }
            times[i].average = times[i].marcado / times[i].recebido;
        }

        // Ordenação O(N log N)
        sort(times.begin() + 1, times.end(), compara);

        // Impressão otimizada
        cout << "Instancia " << count++ << "\n";
        for (int i = 1; i <= casos; i++) {
            cout << times[i].id << (i == casos ? "" : " ");
        }
        cout << "\n";
    }

    return 0;
}