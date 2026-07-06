#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

int main() {
    // Otimização de I/O para atingir alta performance no Beecrowd
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;
    
    string linha;
    getline(cin, linha); // Consome a quebra de linha deixada pelo 'cin >> n'

    while (n--) {
        getline(cin, linha);
        stringstream ss(linha);
        string palavra;
        vector<string> palavras;
        
        // Extrai as palavras diretamente para o vetor
        while (ss >> palavra) {
            palavras.push_back(palavra);
        }
        
        // stable_sort garante a ordem de estabilidade: palavras de mesmo tamanho 
        // mantêm a posição relativa original automaticamente.
        stable_sort(palavras.begin(), palavras.end(), [](const string& a, const string& b) {
            return a.length() > b.length();
        });
        
        // Impressão otimizada
        for (size_t i = 0; i < palavras.size(); ++i) {
            cout << palavras[i] << (i == palavras.size() - 1 ? "" : " ");
        }
        cout << "\n";
    }

    return 0;
}