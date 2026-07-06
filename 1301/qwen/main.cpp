#include <cstdio>

const int MAXN = 100100;
#define LSOne(S) ((S) & (-(S)))

// --- BITs ---
// bit_zero: contagem de zeros (soma)
// bit_neg:  paridade de negativos (XOR — mais leve que soma)
int bit_zero[MAXN];
int bit_neg[MAXN];
int vetor[MAXN];

inline void update_zero(int pos, int val) {
    for (; pos < MAXN; pos += LSOne(pos))
        bit_zero[pos] += val;
}

inline int query_zero(int pos) {
    int s = 0;
    for (; pos > 0; pos -= LSOne(pos))
        s += bit_zero[pos];
    return s;
}

inline void update_neg(int pos, int val) {
    for (; pos < MAXN; pos += LSOne(pos))
        bit_neg[pos] ^= val;
}

inline int query_neg(int pos) {
    int s = 0;
    for (; pos > 0; pos -= LSOne(pos))
        s ^= bit_neg[pos];
    return s;
}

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

inline bool read_int(int &x) {
    int c = next_char();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) return false;
        c = next_char();
    }
    int sign = 1;
    if (c == '-') { sign = -1; c = next_char(); }
    x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = next_char();
    }
    x *= sign;
    return true;
}

inline char read_op() {
    int c = next_char();
    while (c != 'C' && c != 'P' && c != EOF)
        c = next_char();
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

inline int normalize(int v) {
    if (v > 0) return 1;
    if (v < 0) return -1;
    return 0;
}

int main() {
    int n, k;
    while (read_int(n)) {
        read_int(k);

        // Leitura e construção das BITs
        for (int i = 1; i <= n; ++i) {
            int v;
            read_int(v);
            vetor[i] = normalize(v);
            if (vetor[i] == 0)
                update_zero(i, 1);
            else if (vetor[i] == -1)
                update_neg(i, 1);
        }

        while (k--) {
            char op = read_op();
            int u, v;
            read_int(u);
            read_int(v);

            if (op == 'C') {
                int new_v = normalize(v);
                if (vetor[u] == new_v) continue;

                // Transição explícita: remove o antigo, insere o novo
                int old_v = vetor[u];
                if (old_v == 0)       update_zero(u, -1);
                else if (old_v == -1) update_neg(u, 1);   // XOR desfaz

                if (new_v == 0)       update_zero(u, 1);
                else if (new_v == -1) update_neg(u, 1);   // XOR flipa

                vetor[u] = new_v;
            } else {
                // Query 'P': produto do intervalo [u, v]
                int zeros = query_zero(v) - query_zero(u - 1);
                if (zeros > 0) {
                    write_char('0');
                } else {
                    int negs = query_neg(v) ^ query_neg(u - 1);
                    write_char(negs ? '-' : '+');
                }
            }
        }
        write_char('\n');

        // Limpeza seletiva: desfaz apenas as updates efetivamente feitas
        // O(n log MAXN) no pior caso, mas evita memset de MAXN ints
        for (int i = 1; i <= n; ++i) {
            if (vetor[i] == 0)       update_zero(i, -1);
            else if (vetor[i] == -1) update_neg(i, 1);
        }
    }
    flush_out();
    return 0;
}