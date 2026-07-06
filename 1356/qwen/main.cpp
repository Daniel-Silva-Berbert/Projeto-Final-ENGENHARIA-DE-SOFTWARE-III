#include <cstdio>
#include <cstring>

const int MAXN = 100010;
#define LSOne(S) ((S) & (-(S)))

typedef long long ll;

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

inline ll read_ll() {
    ll x = 0;
    int c = next_char();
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
    while (c != 'E' && c != 'H' && c != EOF)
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

inline void write_ll(ll x) {
    if (out_pos >= (1 << 16) - 24) flush_out();
    if (x == 0) {
        out_buf[out_pos++] = '0';
        return;
    }
    char tmp[20];
    int len = 0;
    while (x > 0) {
        tmp[len++] = '0' + (int)(x % 10);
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

// --- Dados globais ---
static ll vetor[MAXN];
static ll bit[MAXN];
static ll powB[MAXN];     // powB[k] = B^k mod MODULO
static ll invPowB[MAXN];  // invPowB[k] = inv(B^k) mod MODULO
static ll B, MODULO, L, N;

// Exponenciação rápida iterativa (usada apenas na pré-computação)
inline ll fast_expo(ll base, ll expo) {
    ll result = 1;
    base %= MODULO;
    while (expo > 0) {
        if (expo & 1LL) result = (result * base) % MODULO;
        base = (base * base) % MODULO;
        expo >>= 1LL;
    }
    return result;
}

inline ll inv(ll val) {
    return fast_expo(val, MODULO - 2LL);
}

// BIT com subtração condicional em vez de % MODULO
inline void update(ll pos, ll val) {
    val %= MODULO;
    if (val < 0) val += MODULO;
    while (pos <= L) {
        bit[pos] += val;
        if (bit[pos] >= MODULO) bit[pos] -= MODULO;
        pos += LSOne(pos);
    }
}

inline ll sum(ll pos) {
    ll ans = 0;
    while (pos > 0) {
        ans += bit[pos];
        pos -= LSOne(pos);
    }
    return ans % MODULO;
}

int main() {
    while (true) {
        B      = read_ll();
        MODULO = read_ll();
        L      = read_ll();
        N      = read_ll();
        if (B == 0 && MODULO == 0 && L == 0 && N == 0) break;

        // Pré-computação O(L): potências de B e seus inversos
        powB[0] = 1;
        for (ll i = 1; i <= L; ++i)
            powB[i] = (powB[i - 1] * (B % MODULO)) % MODULO;

        ll invB = inv(B % MODULO);
        invPowB[0] = 1;
        for (ll i = 1; i <= L; ++i)
            invPowB[i] = (invPowB[i - 1] * invB) % MODULO;

        // Limpeza seletiva: apenas bit[1..L]
        memset(bit, 0, sizeof(ll) * (L + 1));
        memset(vetor, 0, sizeof(ll) * (L + 1));

        while (N--) {
            char op = read_op();
            if (op == 'E') {
                ll pos = read_ll();
                ll val = read_ll();

                ll novo_val = (powB[L - pos + 1] * (val % MODULO)) % MODULO;
                ll delta    = novo_val - vetor[pos];
                if (delta < 0) delta += MODULO;

                vetor[pos] = novo_val;
                update(pos, delta);
            } else { // op == 'H'
                ll ini = read_ll();
                ll fim = read_ll();

                ll val = (sum(fim) - sum(ini - 1)) % MODULO;
                if (val < 0) val += MODULO;

                ll resultado = (val * invPowB[L - fim + 1]) % MODULO;
                write_ll(resultado);
                write_char('\n');
            }
        }
        write_str("-\n");
    }
    flush_out();
    return 0;
}