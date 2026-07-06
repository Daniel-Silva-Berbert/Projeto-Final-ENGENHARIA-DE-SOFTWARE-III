#include <iostream>
#include <string>

using namespace std;

int main() {
    // Desativa a sincronização com stdio do C para máxima velocidade de I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string expressao;
    
    // getline lê a linha inteira (incluindo espaços) até o EOF
    while (getline(cin, expressao)) {
        int abertos = 0;
        bool erro = false;

        // Loop baseado em intervalo (range-based for) para sintaxe mais limpa
        for (char c : expressao) {
            if (c == '(') {
                abertos++;
            } else if (c == ')') {
                if (abertos > 0) {
                    abertos--;
                } else {
                    // Tenta fechar sem ter aberto: expressão inválida.
                    erro = true;
                    break; // Interrompe imediatamente para economizar tempo
                }
            }
        }

        // Se não houve falha de fechamento e não sobrou nenhum parêntese aberto
        if (!erro && abertos == 0) {
            cout << "correct\n";
        } else {
            cout << "incorrect\n";
        }
    }

    return 0;
}