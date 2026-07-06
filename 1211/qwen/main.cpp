#include <cstdio>
#include <cstring>

const int MAXN = 100010;
const int MAXL = 25;
const int MAX_NODES = MAXN * MAXL;

// --- Trie estática ---
int trie[MAX_NODES][26];
int count[MAX_NODES];
int depth[MAX_NODES];
int node_cnt = 1;

inline void trie_init() {
    node_cnt = 1;
    memset(trie[0], 0, sizeof(trie[0]));
    count[0] = 0;
    depth[0] = 0;
}

inline void trie_insert(const char* s) {
    int curr = 0;
    for (int i = 0; s[i]; ++i) {
        int c = s[i] - 'a';
        if (!trie[curr][c]) {
            memset(trie[node_cnt], 0, sizeof(trie[node_cnt]));
            count[node_cnt] = 0;
            depth[node_cnt] = depth[curr] + 1;
            trie[curr][c] = node_cnt++;
        }
        curr = trie[curr][c];
        count[curr]++;
    }
}

// --- Fast I/O ---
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

inline void write_int(long long x) {
    if (out_pos >= (1 << 16) - 20) flush_out();
    if (x == 0) {
        out_buf[out_pos++] = '0';
    } else {
        char tmp[20];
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

static char str_buf[MAXL];

int main() {
    int n;
    while ((n = read_int()) > 0) {
        trie_init();

        for (int i = 0; i < n; ++i) {
            read_string(str_buf);
            trie_insert(str_buf);
        }

        long long resp = 0;
        for (int i = 1; i < node_cnt; ++i) {
            if (count[i] > 1) {
                resp += (long long)depth[i] * (count[i] - 1);
            }
        }

        write_int(resp);
    }
    flush_out();
    return 0;
}