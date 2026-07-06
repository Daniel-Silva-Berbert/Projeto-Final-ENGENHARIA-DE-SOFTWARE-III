#include <cstdio>

const int MAXT = 1010;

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

inline void write_str(const char* s) {
    while (*s) {
        if (out_pos >= (1 << 16) - 32) flush_out();
        out_buf[out_pos++] = *s++;
    }
}

// --- Fila circular ---
static int fila[MAXT];

// Calcula a última carta restante em O(1) usando a fórmula de Josephus (k=2)
inline int remaining_card(int n) {
    // Encontra a maior potência de 2 <= n
    int p = 1;
    while (p * 2 <= n) p <<= 1;
    int L = n - p;
    return (L == 0) ? n : (L << 1);
}

int main() {
    int n;
    while ((n = read_int()) > 0) {
        // Inicializa a fila circular: índices em [0, n)
        for (int i = 0; i < n; ++i) fila[i] = i + 1;

        int ini = 0, tam = n;

        write_str("Discarded cards:");

        // Simula os descartes — O(n) tempo
        for (int i = 0; i < n - 1; ++i) {
            write_char(' ');
            write_int(fila[ini]);           // carta descartada

            ini = (ini + 1) % n;            // pop
            fila[(ini + tam - 2) % n] = fila[ini]; // move próxima para o fim
            ini = (ini + 1) % n;            // pop da carta movida
            --tam;

            if (i < n - 2) write_char(',');
        }

        write_char('\n');
        write_str("Remaining card: ");
        write_int(remaining_card(n));       // O(1) em vez de O(n)
        write_char('\n');
    }
    flush_out();
    return 0;
}