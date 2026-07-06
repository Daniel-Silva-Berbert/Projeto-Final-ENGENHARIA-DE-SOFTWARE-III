#include <cstdio>
#include <algorithm>

const int MAXN = 110;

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

inline double read_double() {
    double x = 0.0, frac = 0.0, div = 1.0;
    int c = next_char(), sign = 1;
    while (c != '-' && c != '.' && (c < '0' || c > '9')) {
        if (c == EOF) return 0.0;
        c = next_char();
    }
    if (c == '-') { sign = -1; c = next_char(); }
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = next_char();
    }
    if (c == '.') {
        c = next_char();
        while (c >= '0' && c <= '9') {
            frac = frac * 10 + (c - '0');
            div *= 10;
            c = next_char();
        }
        x += frac / div;
    }
    return x * sign;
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

// --- Dados dos times ---
static int    pontuacoes[MAXN];
static double marcado[MAXN];
static double recebido[MAXN];
static double razao[MAXN];      // Pré-computado: marcado/recebido
static int    times[MAXN];

// Comparador inline — sem efeitos colaterais
inline bool compara(int x, int y) {
    if (pontuacoes[x] != pontuacoes[y])
        return pontuacoes[x] > pontuacoes[y];
    
    // Razão marcado/recebido (já pré-computada com a regra do original)
    if (razao[x] != razao[y])
        return razao[x] > razao[y];
    
    // Pontos marcados (desempate)
    if (marcado[x] != marcado[y])
        return marcado[x] > marcado[y];
    
    // Índice do time (desempate final)
    return x < y;
}

int main() {
    int casos;
    int instancia = 1;
    bool primeiro = true;

    while ((casos = read_int()) > 0) {
        // Inicialização
        for (int i = 1; i <= casos; ++i) {
            times[i]      = i;
            pontuacoes[i] = 0;
            marcado[i]    = 0.0;
            recebido[i]   = 0.0;
        }

        // Leitura das partidas
        int num_partidas = (casos * (casos - 1)) / 2;
        for (int i = 0; i < num_partidas; ++i) {
            int    t1 = read_int();
            double p1 = read_double();
            int    t2 = read_int();
            double p2 = read_double();

            if (p1 > p2) {
                pontuacoes[t1] += 2;
                pontuacoes[t2] += 1;
            } else {
                pontuacoes[t1] += 1;
                pontuacoes[t2] += 2;
            }
            marcado[t1]  += p1;
            recebido[t1] += p2;
            marcado[t2]  += p2;
            recebido[t2] += p1;
        }

        // Pré-computa as razões UMA VEZ — replica a regra do original
        // (recebido=0 é tratado como 1.0 para fins de divisão)
        for (int i = 1; i <= casos; ++i) {
            double rec = (recebido[i] == 0.0) ? 1.0 : recebido[i];
            razao[i] = marcado[i] / rec;
        }

        // Ordenação com comparador puro (sem efeitos colaterais)
        std::sort(times + 1, times + casos + 1, compara);

        // Saída bufferizada
        if (!primeiro) write_char('\n');
        primeiro = false;

        write_str("Instancia ");
        write_int(instancia++);
        write_char('\n');

        for (int i = 1; i <= casos; ++i) {
            if (i > 1) write_char(' ');
            write_int(times[i]);
        }
        write_char('\n');
    }
    flush_out();
    return 0;
}