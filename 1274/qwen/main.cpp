#include <cstdio>
#include <cstring>

const int MAXN = 65;
const int MAX_SWAPS = 2000;  // n*(n-1)/2 com n=60 ≈ 1770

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

inline void write_str(const char* s) {
    while (*s) {
        if (out_pos >= (1 << 16) - 32) flush_out();
        out_buf[out_pos++] = *s++;
    }
}

// --- Estruturas estáticas ---
static int  vetor[MAXN];
static int  pos[MAXN];     // pos[v] = posição atual do valor v
static bool seen[MAXN];    // detecção de duplicatas em O(1)
static int  swaps[MAX_SWAPS];

int main() {
    int ordem;
    while ((ordem = read_int()) > 0) {
        // Limpeza seletiva: apenas posições [1..ordem]
        memset(seen + 1, 0, sizeof(bool) * ordem);
        bool duplicate = false;

        // Leitura + construção do mapeamento posição ↔ valor
        for (int i = 1; i <= ordem; ++i) {
            int v = read_int();
            vetor[i] = v;
            if (v < 1 || v > ordem || seen[v]) {
                duplicate = true;
            } else {
                seen[v] = true;
                pos[v] = i;
            }
        }

        if (duplicate) {
            write_str("No solution\n");
            continue;
        }

        // Bubble sort otimizado: busca O(1) via pos[]
        int swap_count = 0;
        for (int i = 1; i <= ordem; ++i) {
            int indice = pos[i];
            // Empurra o valor i da posição 'indice' até a posição i
            for (int k = indice - 1; k >= i; --k) {
                swaps[swap_count++] = k;

                // Atualiza vetor e pos em O(1) após a troca
                int val_left  = vetor[k];
                int val_right = vetor[k + 1];
                vetor[k]     = val_right;
                vetor[k + 1] = val_left;
                pos[val_left]  = k + 1;
                pos[val_right] = k;
            }
        }

        // Saída bufferizada
        write_int(swap_count);
        for (int i = 0; i < swap_count; ++i) {
            write_char(' ');
            write_int(swaps[i]);
        }
        write_char('\n');
    }
    flush_out();
    return 0;
}