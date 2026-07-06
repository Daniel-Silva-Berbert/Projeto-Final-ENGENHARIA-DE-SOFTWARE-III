#include <cstdio>

const int MAXOPS = 100000 + 5; // ajuste seguro para número máximo de operações

// Pilha (stack)
struct FastStack {
    int a[MAXOPS];
    int top = 0;
    inline void push(int x) { a[++top] = x; }
    inline bool empty() const { return top == 0; }
    inline int topv() const { return a[top]; }
    inline void pop() { if (top) --top; }
    inline void clear() { top = 0; }
};

// Fila (queue) - implementação circular
struct FastQueue {
    int a[MAXOPS];
    int head = 0, tail = 0; // elementos em [head, tail)
    inline void push(int x) { a[tail++] = x; }
    inline bool empty() const { return head == tail; }
    inline int front() const { return a[head]; }
    inline void pop() { if (head < tail) ++head; }
    inline void clear() { head = tail = 0; }
};

// Max-heap (priority queue)
struct FastHeap {
    int a[MAXOPS];
    int sz = 0;
    inline void clear() { sz = 0; }
    inline bool empty() const { return sz == 0; }
    inline void push(int x) {
        int i = ++sz;
        a[i] = x;
        // sift up
        while (i > 1) {
            int p = i >> 1;
            if (a[p] >= a[i]) break;
            int tmp = a[p]; a[p] = a[i]; a[i] = tmp;
            i = p;
        }
    }
    inline int top() const { return a[1]; }
    inline void pop() {
        if (sz == 0) return;
        a[1] = a[sz--];
        int i = 1;
        while (true) {
            int l = i << 1;
            int r = l + 1;
            int largest = i;
            if (l <= sz && a[l] > a[largest]) largest = l;
            if (r <= sz && a[r] > a[largest]) largest = r;
            if (largest == i) break;
            int tmp = a[i]; a[i] = a[largest]; a[largest] = tmp;
            i = largest;
        }
    }
};

int main() {
    int n;
    while (scanf("%d", &n) == 1) {
        FastStack st; st.clear();
        FastQueue qu; qu.clear();
        FastHeap hp; hp.clear();

        bool isStack = true, isQueue = true, isHeap = true;

        for (int i = 0; i < n; ++i) {
            int op, val;
            scanf("%d %d", &op, &val);
            if (op == 1) {
                if (isStack) st.push(val);
                if (isQueue) qu.push(val);
                if (isHeap) hp.push(val);
            } else { // op == 2
                // pilha
                if (isStack) {
                    if (st.empty() || st.topv() != val) isStack = false;
                    else st.pop();
                }
                // fila
                if (isQueue) {
                    if (qu.empty() || qu.front() != val) isQueue = false;
                    else qu.pop();
                }
                // heap
                if (isHeap) {
                    if (hp.empty() || hp.top() != val) isHeap = false;
                    else hp.pop();
                }
            }
        }

        if (!isStack && !isQueue && !isHeap) {
            printf("impossible\n");
        } else if ((isStack + isQueue + isHeap) > 1) {
            printf("not sure\n");
        } else if (isStack) {
            printf("stack\n");
        } else if (isQueue) {
            printf("queue\n");
        } else {
            printf("priority queue\n");
        }
    }
    return 0;
}
