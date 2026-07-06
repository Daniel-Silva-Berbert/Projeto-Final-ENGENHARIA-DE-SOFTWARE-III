#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    // Otimização extrema de I/O para evitar Time Limit Exceeded (TLE)
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int casos;
    if (!(cin >> casos)) return 0;

    while (casos--) {
        string davez;
        cin >> davez;

        // Ordena a string para garantir a impressão em ordem lexicográfica crescente
        sort(davez.begin(), davez.end());

        do {
            // Imprime a string inteira de uma vez e quebra a linha
            cout << davez << '\n';
        } while (next_permutation(davez.begin(), davez.end()));

        cout << '\n'; // Linha em branco após cada caso de teste
    }

    return 0;
}