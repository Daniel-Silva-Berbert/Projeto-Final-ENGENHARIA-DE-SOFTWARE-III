#include <cstdio>
#include <cstring>

const int MAXN = 1010;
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

inline char read_op() {
    int c = next_char();
    while (c != 'A' && c != 'P' && c != EOF)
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

inline void write_int(int x) {
    if (out_pos >= (1 << 16) - 20) flush_out();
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

// --- BIT 2D (Fenwick Tree) ---
int bit[MAXN][MAXN];

inline void update(int x, int y, int val) {
    for (int i = x; i < MAXN; i += LSOne(i)) {
        for (int j = y; j < MAXN; j += LSOne(j)) {
            bit[i][j] += val;
        }
    }
}

inline int sum(int x, int y) {
    int s = 0;
    for (int i = x; i > 0; i -= LSOne(i)) {
        for (int j = y; j > 0; j -= LSOne(j)) {
            s += bit[i][j];
        }
    }
    return s;
}

inline int query(int x1, int y1, int x2, int y2) {
    return sum(x2, y2) + sum(x1 - 1, y1 - 1) - sum(x1 - 1, y2) - sum(x2, y1 - 1);
}

inline void swap_int(int &a, int &b) {
    int tmp = a;
    a = b;
    b = tmp;
}

int main() {
    int x, y, z;
    while ((x = read_int()) > 0) {
        y = read_int();
        z = read_int();
        if (x == 0 && y == 0 && z == 0) break;

        memset(bit, 0, sizeof(bit));  // limpeza correta de toda a BIT

        int q = read_int();
        while (q--) {
            char op = read_op();
            if (op == 'A') {
                int a = read_int();
                int b = read_int() + 1;
                int c = read_int() + 1;
                update(b, c, a);
            } else if (op == 'P') {
                int a = read_int();
                int b = read_int();
                int c = read_int();
                int d = read_int();
                if (a > c) swap_int(a, c);
                if (b > d) swap_int(b, d);
                write_int(z * query(a + 1, b + 1, c + 1, d + 1));
            }
        }
        out_buf[out_pos++] = '\n';
    }
    flush_out();
    return 0;
}