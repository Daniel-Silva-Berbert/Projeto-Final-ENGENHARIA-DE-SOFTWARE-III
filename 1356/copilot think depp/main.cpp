#include <bits/stdc++.h>
using namespace std;
using ll = long long;

inline ll mod_mul(ll a, ll b, ll mod) {
    return (a % mod) * (b % mod) % mod;
}

ll mod_pow(ll base, ll exp, ll mod) {
    base %= mod;
    ll res = 1 % mod;
    while (exp > 0) {
        if (exp & 1) res = mod_mul(res, base, mod);
        base = mod_mul(base, base, mod);
        exp >>= 1;
    }
    return res;
}

struct Fenwick {
    int n;
    vector<ll> bit;
    ll mod;
    Fenwick() : n(0), mod(1) {}
    void init(int n_, ll mod_) { n = n_; mod = mod_; bit.assign(n + 1, 0); }
    void add(int idx, ll val) {
        val %= mod;
        if (val < 0) val += mod;
        for (; idx <= n; idx += idx & -idx) {
            bit[idx] += val;
            if (bit[idx] >= mod) bit[idx] -= mod;
        }
    }
    ll sumPrefix(int idx) const {
        ll s = 0;
        for (; idx > 0; idx -= idx & -idx) {
            s += bit[idx];
            if (s >= mod) s -= mod;
        }
        return s % mod;
    }
    ll rangeSum(int l, int r) const {
        if (r < l) return 0;
        ll res = (sumPrefix(r) - sumPrefix(l - 1)) % mod;
        if (res < 0) res += mod;
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll B, MODULO, L, N;
    while (scanf("%lld %lld %lld %lld", &B, &MODULO, &L, &N) == 4 &&
           (B || MODULO || L || N)) {

        // Inicializa Fenwick e vetores com tamanho exato L
        Fenwick fw;
        fw.init((int)L, MODULO);
        vector<ll> stored((size_t)L + 1, 0); // valor armazenado em cada posição (já multiplicado por potência)

        // Pré-calcula potências powB[pos] = B^{L-pos+1} mod MODULO
        // e invPowB[pos] = (powB[pos])^{-1} mod MODULO
        // Para isso: invB = B^{-1} mod MODULO (assume MODULO primo como no original)
        ll invB = mod_pow(B % MODULO + MODULO, MODULO - 2, MODULO);
        vector<ll> powB((size_t)L + 1), invPowB((size_t)L + 1);

        // powB[1] = B^{L}, powB[pos+1] = powB[pos] * invB % MODULO
        powB[1] = mod_pow(B % MODULO + MODULO, L, MODULO);
        for (int pos = 2; pos <= (int)L; ++pos) {
            powB[pos] = mod_mul(powB[pos - 1], invB, MODULO);
        }

        // invPowB[1] = invB^{L}, invPowB[pos+1] = invPowB[pos] * B % MODULO
        invPowB[1] = mod_pow(invB, L, MODULO);
        for (int pos = 2; pos <= (int)L; ++pos) {
            invPowB[pos] = mod_mul(invPowB[pos - 1], B % MODULO, MODULO);
        }

        while (N--) {
            char op;
            scanf(" %c", &op);
            if (op == 'E') {
                ll pos, val;
                scanf("%lld %lld", &pos, &val);
                // remove valor antigo
                if (stored[pos] != 0) {
                    fw.add((int)pos, (MODULO - stored[pos]) % MODULO);
                    stored[pos] = 0;
                }
                // calcula novo valor codificado e atualiza BIT
                ll encoded = mod_mul(powB[(size_t)pos], (val % MODULO + MODULO) % MODULO, MODULO);
                stored[pos] = encoded;
                fw.add((int)pos, encoded);
            } else if (op == 'H') {
                ll ini, fim;
                scanf("%lld %lld", &ini, &fim);
                ll seg = fw.rangeSum((int)ini, (int)fim);
                // divide por powB[fim] multiplicando por invPowB[fim]
                ll ans = mod_mul(seg, invPowB[(size_t)fim], MODULO);
                printf("%lld\n", ans);
            }
        }
        printf("-\n");
    }
    return 0;
}
