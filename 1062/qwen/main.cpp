#include <cstdio>

const int MAXN = 1010;

// --- Fast I/O com buffer customizado ---
static char in_buf[1 << 16];
static int  in_pos = 0, in_len = 0;

inline char next_char() {
    if (in_pos == in_len) {
        in_len = fread(in_buf, 1, sizeof(in_buf), stdin);
        in_pos = 0;
        if (in_len == 0) return EOF;
    }
    return in_buf[in_pos++];
}

inline int read_int() {
    int x = 0;
    char c = next_char();
    while (c < '0' || c > '9') {
        if (c == EOF) return -1;
        c = next_char();
    }
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = next_char();
    }
    return x;
}

int main() {
    int saida[MAXN], pilha[MAXN];
    int n;

    while ((n = read_int()) > 0) {
        int s1;
        while ((s1 = read_int()) > 0) {
            saida[1] = s1;
            for (int i = 2; i <= n; ++i)
                saida[i] = read_int();

            // Simulação da pilha com operações inlined
            int tam = 0;
            int j   = 1;
            pilha[++tam] = j++;
            bool ok = true;

            for (int i = 1; i <= n; ++i) {
                int alvo = saida[i];

                // Empilha até encontrar o alvo ou esgotar a entrada
                while (pilha[tam] != alvo && j <= n)
                    pilha[++tam] = j++;

                if (pilha[tam] == alvo) {
                    --tam;               // pop inlined
                } else {
                    puts("No");
                    ok = false;
                    break;
                }
            }

            if (ok) puts("Yes");
        }
        putchar('\n');
    }
    return 0;
}