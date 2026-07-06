#include <cstdio>
#include <cstring>

const int MAXN = 100100;
#define LSOne(S) ((S) & (-(S)))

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

inline void write_str(const char* s) {
    int len = 0;
    while (s[len]) ++len;
    if (out_pos + len > (1 << 16) - 64) flush_out();
    while (*s) out_buf[out_pos++] = *s++;
}

// --- BIT (Fenwick Tree) ---
int bits[MAXN];

inline void update(int x) {
    for (; x < MAXN; x += LSOne(x))
        bits[x]++;
}

inline int sum(int x) {
    int s = 0;
    for (; x > 0; x -= LSOne(x))
        s += bits[x];
    return s;
}

int main() {
    int n;
    while ((n = read_int()) > 0) {
        memset(bits, 0, sizeof(bits));   // limpeza correta de toda a BIT
        int paridade = 0;

        for (int i = 1; i <= n; ++i) {
            int temp = read_int();
            update(temp);

            // Otimização-chave: em vez de sum(n) - sum(temp),
            // usamos (i-1) - sum(temp), pois (i-1) é o total já inserido.
            int maiores = (i - 1) - sum(temp);
            paridade ^= (maiores & 1);
        }

        write_str(paridade == 0 ? "Carlos\n" : "Marcelo\n");
    }
    flush_out();
    return 0;
}