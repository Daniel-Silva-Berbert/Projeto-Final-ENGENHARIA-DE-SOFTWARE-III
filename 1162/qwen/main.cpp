#include <cstdio>
#include <cstring>
#include <algorithm>

const int MAXN = 100100;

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
    while (*s) {
        if (out_pos >= (1 << 16) - 64) flush_out();
        out_buf[out_pos++] = *s++;
    }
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

// --- BIT (Fenwick Tree) ---
#define LSOne(S) ((S) & (-(S)))

static int bit[MAXN];

inline void bit_update(int x, int val, int n) {
    for (; x <= n; x += LSOne(x))
        bit[x] += val;
}

inline int bit_query(int x) {
    int s = 0;
    for (; x > 0; x -= LSOne(x))
        s += bit[x];
    return s;
}

// --- Compressão de coordenadas ---
static int arr[MAXN];
static int sorted[MAXN];

int main() {
    int casos = read_int();
    if (casos < 0) return 0;

    while (casos-- > 0) {
        int n = read_int();
        for (int i = 0; i < n; ++i) {
            arr[i] = read_int();
            sorted[i] = arr[i];
        }

        // Compressão de coordenadas: mapeia valores para ranks [1..m]
        std::sort(sorted, sorted + n);
        int m = std::unique(sorted, sorted + n) - sorted;

        // Limpa apenas a parte usada da BIT
        memset(bit, 0, sizeof(int) * (m + 1));

        long long inversoes = 0;

        for (int i = 0; i < n; ++i) {
            // Rank do elemento atual (1-indexed)
            int rank = (int)(std::lower_bound(sorted, sorted + m, arr[i]) - sorted) + 1;

            // Elementos maiores já inseridos = (total inserido) - (elementos <= rank)
            int maiores = i - bit_query(rank);
            inversoes += maiores;

            bit_update(rank, 1, m);
        }

        write_str("Optimal train swapping takes ");
        write_int((int)inversoes);
        write_str(" swaps.\n");
    }
    flush_out();
    return 0;
}