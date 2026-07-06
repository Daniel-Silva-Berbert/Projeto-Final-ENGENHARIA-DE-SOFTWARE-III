#include <cstdio>

const int MAXN = 10010;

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

inline void write_int(int x) {
    if (out_pos >= (1 << 16) - 20) flush_out();
    if (x == 0) {
        out_buf[out_pos++] = '0';
        return;
    }
    char tmp[12];
    int len = 0;
    while (x > 0) {
        tmp[len++] = '0' + (x % 10);
        x /= 10;
    }
    for (int i = len - 1; i >= 0; --i)
        out_buf[out_pos++] = tmp[i];
}

// --- Arrays estáticos ---
static int vetor[MAXN];
static int pos[MAXN];

int main() {
    int TC = read_int();
    if (TC < 0) return 0;

    while (TC-- > 0) {
        int n = read_int();

        // Leitura + construção do mapeamento posição ↔ valor
        for (int i = 1; i <= n; ++i) {
            int v = read_int();
            vetor[i] = v;
            pos[v] = i;
        }

        // Conta trocas: decomposição em ciclos
        int trocas = 0;
        for (int i = 1; i <= n; ++i) {
            if (vetor[i] == i) continue;

            ++trocas;
            int queremos = pos[i];
            int old = vetor[i];

            // Realiza a troca
            vetor[queremos] = old;
            vetor[i] = i;

            // Atualiza o mapeamento de posições
            pos[old] = queremos;
            pos[i] = i;
        }

        write_int(trocas);
        write_char('\n');
    }
    flush_out();
    return 0;
}