#include <iostream>
#include <string>

using namespace std;

int main() {
    // Desativa a sincronização com stdio do C para máxima velocidade de I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    // O if previne falhas de execução caso o arquivo termine inesperadamente
    if (!(cin >> n)) return 0;

    while (n--) {
        string pedras;
        cin >> pedras;

        int abertos = 0;
        int diamantes = 0;

        for (char davez : pedras) {
            if (davez == '<') {
                abertos++; // Guarda a "metade" esquerda de um diamante
            } else if (davez == '>' && abertos > 0) {
                // Se achou a "metade" direita e havia uma esquerda esperando
                abertos--; 
                diamantes++; // Forma um diamante
            }
        }

        cout << diamantes << "\n";
    }

    return 0;
}