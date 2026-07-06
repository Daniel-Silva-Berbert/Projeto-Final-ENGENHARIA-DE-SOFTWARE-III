#include <bits/stdc++.h>
using namespace std;

static inline int fastInt() {
    int x = 0, c = getchar_unlocked();
    while (c <= ' ') c = getchar_unlocked();
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar_unlocked();
    }
    return x;
}

static inline char fastChar() {
    int c = getchar_unlocked();
    while (c <= ' ') c = getchar_unlocked();
    return (char)c;
}

int main() {
    const int MAX = 35;            // margem segura para n <= 30
    char entrada[MAX], saida[MAX];
    char pilha[MAX];
    int n;

    while ((n = fastInt()) != 0) {
        // ler sequências (1..n) -> usaremos 0..n-1
        for (int i = 0; i < n; ++i) entrada[i] = fastChar();
        for (int i = 0; i < n; ++i) saida[i] = fastChar();

        string out;
        out.reserve(2 * n + 20);   // reserva aproximada para evitar realocações

        int top = -1;              // índice do topo da pilha (-1 = vazia)
        int j = 0;                 // índice de leitura da entrada

        // empilha o primeiro elemento se existir
        if (n > 0) {
            pilha[++top] = entrada[j++];
            out.push_back('I');
        }

        bool impossible = false;
        for (int i = 0; i < n; ++i) {
            // empilha até que o topo seja o desejado ou até acabar a entrada
            while (top >= 0 && pilha[top] != saida[i] && j < n) {
                pilha[++top] = entrada[j++];
                out.push_back('I');
            }
            // se topo corresponde, desempilha
            if (top >= 0 && pilha[top] == saida[i]) {
                --top;
                out.push_back('R');
            } else {
                // se não for possível produzir saida[i]
                out += " Impossible";
                impossible = true;
                break;
            }
        }
        out.push_back('\n');
        // imprime resultado do caso
        fputs(out.c_str(), stdout);
    }
    return 0;
}
