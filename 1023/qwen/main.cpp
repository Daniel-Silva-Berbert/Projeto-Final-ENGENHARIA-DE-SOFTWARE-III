#include <cstdio>

const int MAX_CONSUMO = 201;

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

// Formata um double com 2 casas decimais (truncamento via -0.004999)
// Equivalente a printf("%.2lf", valor)
inline void write_double_2(double valor) {
    if (out_pos >= (1 << 16) - 32) flush_out();
    if (valor < 0) {
        write_char('-');
        valor = -valor;
    }
    // Multiplica por 100 e trunca (o -0.004999 já foi aplicado pelo chamador)
    long long centavos = (long long)valor;
    write_int((int)centavos);
    write_char('.');
    int frac = (int)((valor - (double)centavos) * 100.0 + 0.5);
    if (frac >= 100) frac = 99;  // segurança contra arredondamento
    if (frac < 10) write_char('0');
    write_int(frac);
}

// --- Dados ---
static int consumismo[MAX_CONSUMO];
static int used_slots[MAX_CONSUMO];  // para limpeza seletiva

int main() {
    int n;
    int cidade = 0;

    while ((n = read_int()) > 0) {
        int used_count = 0;

        int total      = 0;
        int populacao  = 0;

        for (int i = 0; i < n; ++i) {
            int pessoas = read_int();
            int consumo = read_int();
            total      += consumo;
            populacao  += pessoas;

            int faixa = consumo / pessoas;
            if (consumismo[faixa] == 0) {
                used_slots[used_count++] = faixa;
            }
            consumismo[faixa] += pessoas;
        }

        // Saída do cabeçalho
        if (cidade > 0) write_char('\n');
        ++cidade;
        write_str("Cidade# ");
        write_int(cidade);
        write_str(":\n");

        // Ordena as faixas usadas (insertion sort — k pequeno)
        for (int i = 1; i < used_count; ++i) {
            int key = used_slots[i];
            int j = i - 1;
            while (j >= 0 && used_slots[j] > key) {
                used_slots[j + 1] = used_slots[j];
                --j;
            }
            used_slots[j + 1] = key;
        }

        // Imprime faixas em ordem crescente
        bool primeiro = true;
        for (int i = 0; i < used_count; ++i) {
            int faixa = used_slots[i];
            if (!primeiro) write_char(' ');
            primeiro = false;
            write_int(consumismo[faixa]);
            write_char('-');
            write_int(faixa);
        }
        write_char('\n');

        // Consumo médio com truncamento (via -0.004999)
        double media = (double)total / (double)populacao - 0.004999;
        write_str("Consumo medio: ");
        write_double_2(media);
        write_str(" m3.\n");

        // Limpeza seletiva: apenas faixas usadas
        for (int i = 0; i < used_count; ++i)
            consumismo[used_slots[i]] = 0;
    }

    flush_out();
    return 0;
}