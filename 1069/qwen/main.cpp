#include <cstdio>

// --- Fast I/O com buffer customizado ---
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

// --- Buffer de saída para minimizar writes ---
static char out_buf[1 << 16];
static int  out_pos = 0;

inline void flush_out() {
    fwrite(out_buf, 1, out_pos, stdout);
    out_pos = 0;
}

inline void write_int(int x) {
    if (out_pos > (1 << 16) - 20) flush_out();
    if (x == 0) {
        out_buf[out_pos++] = '0';
    } else {
        char tmp[12];
        int len = 0;
        while (x > 0) {
            tmp[len++] = '0' + (x % 10);
            x /= 10;
        }
        for (int i = len - 1; i >= 0; --i)
            out_buf[out_pos++] = tmp[i];
    }
    out_buf[out_pos++] = '\n';
}

int main() {
    int n = read_int();
    if (n < 0) return 0;

    while (n-- > 0) {
        int resposta = 0;
        int abertos  = 0;   // substitui a pilha: conta '<' disponíveis
        int c = next_char();

        // Pula espaços em branco antes da string
        while (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
            c = next_char();
            if (c == EOF) goto fim;
        }

        // Processa caractere por caractere — O(m) tempo, O(1) espaço
        while (c != ' ' && c != '\n' && c != '\r' && c != '\t' && c != EOF) {
            if (c == '<') {
                ++abertos;
            } else if (c == '>') {
                if (abertos > 0) {
                    --abertos;
                    ++resposta;
                }
                // Se abertos == 0, o '>' é descartado (antes era empilhado inutilmente)
            }
            c = next_char();
        }

        write_int(resposta);
    }

fim:
    flush_out();
    return 0;
}