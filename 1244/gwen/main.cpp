#include <cstdio>
#include <cstring>
#include <algorithm>

const int MAX_LINE = 2600;
const int MAX_WORDS = 51;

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

inline void skip_line() {
    int c = next_char();
    while (c != '\n' && c != EOF)
        c = next_char();
}

inline int read_line(char* buf) {
    int len = 0, c = next_char();
    while (c == '\n' || c == '\r')
        c = next_char();
    while (c != '\n' && c != '\r' && c != EOF) {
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

inline void write_str(const char* s, int len) {
    if (out_pos + len >= (1 << 16) - 32) flush_out();
    for (int i = 0; i < len; ++i)
        out_buf[out_pos++] = s[i];
}

// --- Estrutura para ordenação ---
struct Word {
    int start;
    int len;
    int pos;
};

// Functor de comparação para std::sort
struct WordCompare {
    const char* text;
    
    WordCompare(const char* t) : text(t) {}
    
    bool operator()(const Word& a, const Word& b) const {
        if (a.len != b.len)
            return a.len > b.len;  // comprimento decrescente
        return a.pos < b.pos;       // posição original em caso de empate
    }
};

static char line_buf[MAX_LINE];
static Word words[MAX_WORDS];

int main() {
    int n = read_int();
    if (n < 0) return 0;
    skip_line();  // pula o newline após o número

    while (n-- > 0) {
        int line_len = read_line(line_buf);
        int word_count = 0;

        // Parsing manual de palavras — mais rápido que strtok
        int i = 0;
        while (i < line_len) {
            while (i < line_len && line_buf[i] == ' ') ++i;
            if (i >= line_len) break;
            
            int start = i;
            while (i < line_len && line_buf[i] != ' ') ++i;
            
            words[word_count].start = start;
            words[word_count].len = i - start;
            words[word_count].pos = word_count;
            ++word_count;
        }

        // std::sort é mais eficiente que qsort
        std::sort(words, words + word_count, WordCompare(line_buf));

        // Saída bufferizada
        for (int j = 0; j < word_count; ++j) {
            write_str(line_buf + words[j].start, words[j].len);
            if (j < word_count - 1)
                write_char(' ');
        }
        write_char('\n');
    }
    flush_out();
    return 0;
}