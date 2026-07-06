#include <cstdio>

const int MAX = 35;

// --- Fast I/O com fread ---
static char in_buf[1 << 16];
static int  in_pos = 0, in_len = 0;

inline int next_char() {
    if (in_pos == in_len) {
        in_len = fread(in_buf, 1, sizeof(in_buf), stdin);
        in_pos = 0;
        if (in_len == 0) return EOF;
    }
    return in_buf[in_pos++];
}

inline int read_int() {
    int x = 0, c = next_char();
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

// Lê o próximo caractere não-espaço (substitui scanf(" %c"))
inline char read_char() {
    int c = next_char();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
        c = next_char();
        if (c == EOF) return '\0';
    }
    return (char)c;
}

// --- Buffer de saída ---
static char out_buf[1 << 16];
static int  out_pos = 0;

inline void flush_out() {
    fwrite(out_buf, 1, out_pos, stdout);
    out_pos = 0;
}

inline void write_char(char c) {
    if (out_pos >= (1 << 16) - 32) flush_out();
    out_buf[out_pos++] = c;
}

inline void write_str(const char* s) {
    while (*s) {
        if (out_pos >= (1 << 16) - 32) flush_out();
        out_buf[out_pos++] = *s++;
    }
}

// Arrays locais ao main (cache-friendly)
static char entrada[MAX];
static char saida[MAX];
static char pilha[MAX];

int main() {
    int n;
    while ((n = read_int()) > 0) {
        // Leitura das sequências
        for (int i = 1; i <= n; ++i)
            entrada[i] = read_char();
        for (int i = 1; i <= n; ++i)
            saida[i] = read_char();

        // Simulação da pilha com operações inlined
        int tam = 0;
        int j = 1;
        bool possible = true;

        // Primeiro push
        pilha[++tam] = entrada[j++];
        write_char('I');

        for (int i = 1; i <= n; ++i) {
            char alvo = saida[i];

            // Empilha até encontrar o alvo ou esgotar a entrada
            while (tam > 0 && pilha[tam] != alvo && j <= n) {
                pilha[++tam] = entrada[j++];
                write_char('I');
            }

            if (tam > 0 && pilha[tam] == alvo) {
                --tam;  // pop inlined
                write_char('R');
            } else {
                write_str(" Impossible");
                possible = false;
                break;
            }
        }

        write_char('\n');
    }
    flush_out();
    return 0;
}