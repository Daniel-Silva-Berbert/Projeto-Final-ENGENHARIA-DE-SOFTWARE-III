#include <cstdio>
#include <algorithm>

const int MAXN = 1010;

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
        if (out_pos >= (1 << 16) - 32) flush_out();
        out_buf[out_pos++] = *s++;
    }
}

// --- Stack estática ---
static int stack_data[MAXN];
static int stack_top = 0;

inline void stack_push(int x) { stack_data[stack_top++] = x; }
inline int  stack_peek()      { return stack_data[stack_top - 1]; }
inline void stack_pop()       { --stack_top; }
inline void stack_clear()     { stack_top = 0; }

// --- Queue estática (array circular) ---
static int queue_data[MAXN];
static int queue_head = 0, queue_tail = 0, queue_size = 0;

inline void queue_push(int x) {
    queue_data[queue_tail] = x;
    queue_tail = (queue_tail + 1) % MAXN;
    ++queue_size;
}
inline int  queue_front() { return queue_data[queue_head]; }
inline void queue_pop() {
    queue_head = (queue_head + 1) % MAXN;
    --queue_size;
}
inline void queue_clear() { queue_head = queue_tail = queue_size = 0; }

// --- Priority Queue estática (max-heap) ---
static int heap_data[MAXN];
static int heap_size = 0;

inline void heap_swap(int& a, int& b) { int t = a; a = b; b = t; }

inline void heap_sift_up(int pos) {
    while (pos > 1) {
        int parent = pos >> 1;
        if (heap_data[pos] > heap_data[parent]) {
            heap_swap(heap_data[pos], heap_data[parent]);
            pos = parent;
        } else break;
    }
}

inline void heap_sift_down(int pos) {
    while ((pos << 1) <= heap_size) {
        int child = pos << 1;
        if (child + 1 <= heap_size && heap_data[child + 1] > heap_data[child])
            ++child;
        if (heap_data[pos] < heap_data[child]) {
            heap_swap(heap_data[pos], heap_data[child]);
            pos = child;
        } else break;
    }
}

inline void heap_push(int x) {
    heap_data[++heap_size] = x;
    heap_sift_up(heap_size);
}
inline int  heap_peek() { return heap_data[1]; }
inline void heap_pop() {
    heap_data[1] = heap_data[heap_size--];
    if (heap_size > 0) heap_sift_down(1);
}
inline void heap_clear() { heap_size = 0; }

int main() {
    int n;
    while ((n = read_int()) > 0) {
        stack_clear();
        queue_clear();
        heap_clear();
        
        bool ispilha = true, isfila = true, isheap = true;

        for (int i = 0; i < n; ++i) {
            int op    = read_int();
            int valor = read_int();

            // Early exit: se todas já foram descartadas, só consome entrada
            if (!ispilha && !isfila && !isheap) continue;

            if (op == 1) {
                // Operação de inserção
                if (ispilha) stack_push(valor);
                if (isfila)  queue_push(valor);
                if (isheap)  heap_push(valor);
            } else {
                // Operação de remoção — verifica cada estrutura candidata
                if (ispilha) {
                    if (stack_peek() == valor) stack_pop();
                    else ispilha = false;
                }
                if (isfila) {
                    if (queue_front() == valor) queue_pop();
                    else isfila = false;
                }
                if (isheap) {
                    if (heap_peek() == valor) heap_pop();
                    else isheap = false;
                }
            }
        }

        // Determina o resultado
        int count = ispilha + isfila + isheap;
        if (count == 0)
            write_str("impossible\n");
        else if (count > 1)
            write_str("not sure\n");
        else if (ispilha)
            write_str("stack\n");
        else if (isfila)
            write_str("queue\n");
        else
            write_str("priority queue\n");
    }
    flush_out();
    return 0;
}