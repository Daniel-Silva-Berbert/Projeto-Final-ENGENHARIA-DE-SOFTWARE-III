#include <cstdio>
#include <cstring>
#include <algorithm>

const int MAX_CHARS = 256;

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

inline int read_line(char* buf, int max_len) {
    int len = 0, c = next_char();
    while (c == '\n' || c == '\r')
        c = next_char();
    while (c != '\n' && c != '\r' && c != EOF && len < max_len - 1) {
        buf[len++] = c;
        c = next_char();
    }
    buf[len] = '\0';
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

// --- Estrutura para ordenação ---
struct CharFreq {
    int freq;
    int char_code;
};

// Comparador: frequência decrescente, código ASCII crescente
inline bool compare_freq(const CharFreq& a, const CharFreq& b) {
    if (a.freq != b.freq)
        return a.freq > b.freq;
    return a.char_code < b.char_code;
}

static int frequencia[MAX_CHARS];
static CharFreq chars[MAX_CHARS];
static char line_buf[10010];

int main() {
    bool first = false;
    
    while (true) {
        int line_len = read_line(line_buf, sizeof(line_buf));
        if (line_len == 0 && in_pos >= in_len && in_len == 0) break;
        
        if (first) {
            write_char('\n');
        } else {
            first = true;
        }
        
        // Conta frequências
        int unique_count = 0;
        for (int i = 0; i < line_len; ++i) {
            int c = (unsigned char)line_buf[i];
            if (frequencia[c] == 0) {
                chars[unique_count].char_code = c;
                ++unique_count;
            }
            frequencia[c]++;
        }
        
        // Preenche array para ordenação
        for (int i = 0; i < unique_count; ++i) {
            chars[i].freq = frequencia[chars[i].char_code];
        }
        
        // Ordena: frequência decrescente, código ASCII crescente
        std::sort(chars, chars + unique_count, compare_freq);
        
        // Saída bufferizada
        for (int i = 0; i < unique_count; ++i) {
            write_int(chars[i].char_code);
            write_char(' ');
            write_int(chars[i].freq);
            write_char('\n');
        }
        
        // Limpeza seletiva: apenas caracteres usados
        for (int i = 0; i < unique_count; ++i) {
            frequencia[chars[i].char_code] = 0;
        }
    }
    
    flush_out();
    return 0;
}