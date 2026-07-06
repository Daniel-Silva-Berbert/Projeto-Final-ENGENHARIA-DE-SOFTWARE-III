#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    // Otimização extrema de I/O para o Beecrowd
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    while (cin >> n) {
        // ALOCAÇÃO DE ALTA PERFORMANCE:
        // Usamos std::vector pré-alocados com o tamanho exato 'n' para simular 
        // a Pilha e a Fila. Isso elimina o overhead de alocação do std::deque.
        vector<int> pilha(n);
        int topo_pilha = 0; // Ponteiro do topo da pilha

        vector<int> fila(n);
        int comeco_fila = 0, fim_fila = 0; // Ponteiros da fila

        // A priority_queue recebe um vector interno para evitar alocações fragmentadas
        priority_queue<int, vector<int>> heap;

        bool is_pilha = true;
        bool is_fila = true;
        bool is_heap = true;

        for (int i = 0; i < n; i++) {
            int op, valor;
            cin >> op >> valor;

            if (op == 1) {
                // Inserção O(1) direta na memória contígua
                if (is_pilha) pilha[topo_pilha++] = valor;
                if (is_fila)  fila[fim_fila++] = valor;
                if (is_heap)  heap.push(valor);
            } else {
                // Validação da Pilha (LIFO)
                if (is_pilha) {
                    // Correção do Bug: Verifica se a estrutura não está vazia
                    if (topo_pilha > 0 && pilha[topo_pilha - 1] == valor) {
                        topo_pilha--;
                    } else {
                        is_pilha = false;
                    }
                }

                // Validação da Fila (FIFO)
                if (is_fila) {
                    // Correção do Bug: Verifica se a estrutura não está vazia
                    if (comeco_fila < fim_fila && fila[comeco_fila] == valor) {
                        comeco_fila++;
                    } else {
                        is_fila = false;
                    }
                }

                // Validação da Fila de Prioridade (Heap)
                if (is_heap) {
                    // Correção do Bug: Verifica se a estrutura não está vazia
                    if (!heap.empty() && heap.top() == valor) {
                        heap.pop();
                    } else {
                        is_heap = false;
                    }
                }
            }
        }

        // Contabiliza quantas estruturas ainda são válidas
        int estruturas_validas = is_pilha + is_fila + is_heap;

        if (estruturas_validas == 0) {
            cout << "impossible\n";
        } else if (estruturas_validas > 1) {
            cout << "not sure\n";
        } else if (is_pilha) {
            cout << "stack\n";
        } else if (is_fila) {
            cout << "queue\n";
        } else {
            cout << "priority queue\n";
        }
    }

    return 0;
}