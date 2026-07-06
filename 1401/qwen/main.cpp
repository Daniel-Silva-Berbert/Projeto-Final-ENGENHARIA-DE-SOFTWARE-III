#include <cstdio>
#include <cstring>
#include <algorithm>

const int MAXN = 25;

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

inline int read_string(char* s) {
    int len = 0, c = next_char();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
        c = next_char();
        if (c == EOF) return 0;
    }
    while (c != ' ' && c != '\n' && c != '\r' && c != '\t' && c != EOF) {
        s[len++] = c;
        c = next_char();
    }
    s[len] = '\0';
    return len;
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

inline void write_str(const char* s, int len) {
    if (out_pos + len >= (1 << 16) - 32) flush_out();
    memcpy(out_buf + out_pos, s, len);
    out_pos += len;
}

static char davez[MAXN];

int main() {
    int casos = read_int();
    if (casos < 0) return 0;

    while (casos-- > 0) {
        int len = read_string(davez);
        
        // Ordena a string lexicograficamente
        std::sort(davez, davez + len);

        // Gera todas as permutações
        do {
            write_str(davez, len);
            write_char('\n');
        } while (std::next_permutation(davez, davez + len));

        write_char('\n');
    }
    flush_out();
    return 0;
}