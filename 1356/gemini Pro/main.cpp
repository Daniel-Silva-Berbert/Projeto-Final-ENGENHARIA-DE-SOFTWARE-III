#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;

const int MAXN = 100010;
ll vetor[MAXN], bit[MAXN];
ll pot[MAXN], inv_pot[MAXN];
ll B, MODULO, L, N;

// Exponenciação modular iterativa (mais rápida e sem custo de pilha de recursão)
ll fast_expo(ll base, ll expo) {
    ll res = 1;
    base %= MODULO;
    while (expo > 0) {
        if (expo % 2 == 1) res = (res * base) % MODULO;
        base = (base * base) % MODULO;
        expo /= 2;
    }
    return res;
}

// Função segura para operações de módulo com números negativos no C++
inline ll mod_seguro(ll x) {
    ll r = x % MODULO;
    return r < 0 ? r + MODULO : r;
}

inline int LSOne(int S) {
    return S & (-S);
}

// Limite de atualização restrito ao tamanho L do caso atual
void update(int pos, ll val) {
    val = mod_seguro(val);
    while (pos <= L) {
        bit[pos] = mod_seguro(bit[pos] + val);
        pos += LSOne(pos);
    }
}

ll sum(int pos) {
    ll ans = 0;
    while (pos > 0) {
        ans = mod_seguro(ans + bit[pos]);
        pos -= LSOne(pos);
    }
    return ans;
}

ll query(int ini, int fim) {
    ll val = mod_seguro(sum(fim) - sum(ini - 1));
    int expo = L - fim + 1;
    // Multiplicação direta em O(1) graças à pré-computação
    return mod_seguro(val * inv_pot[expo]);
}

int main() {
    // Otimização extrema de leitura e escrita
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    while (cin >> B >> MODULO >> L >> N && (B || MODULO || L || N)) {
        // Limpeza de memória estrita ao tamanho L (O(L) em vez de O(MAXN))
        for (int i = 0; i <= L; i++) {
            bit[i] = 0;
            vetor[i] = 0;
        }

        // PRÉ-COMPUTAÇÃO: Calcula todas as potências e inversos modulares O(L)
        pot[0] = 1;
        inv_pot[0] = 1;
        ll inv_B = fast_expo(B, MODULO - 2); // Pequeno Teorema de Fermat

        for (int i = 1; i <= L; i++) {
            pot[i] = (pot[i - 1] * B) % MODULO;
            inv_pot[i] = (inv_pot[i - 1] * inv_B) % MODULO;
        }

        while (N--) {
            char op;
            cin >> op;
            if (op == 'E') {
                int pos;
                ll val;
                cin >> pos >> val;

                update(pos, -vetor[pos]);
                // Consulta da potência em O(1)
                vetor[pos] = (pot[L - pos + 1] * val) % MODULO;
                update(pos, vetor[pos]);
            } else if (op == 'H') {
                int ini, fim;
                cin >> ini >> fim;
                cout << query(ini, fim) << "\n";
            }
        }
        cout << "-\n";
    }
    return 0;
}