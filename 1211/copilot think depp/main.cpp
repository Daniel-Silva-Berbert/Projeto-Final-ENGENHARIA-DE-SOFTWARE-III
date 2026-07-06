#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while ( (cin >> n) ) {
        vector<string> lista;
        lista.reserve(n);

        string s;
        for (int i = 0; i < n; ++i) {
            cin >> s;
            lista.emplace_back(move(s));
        }

        sort(lista.begin(), lista.end());

        long long resp = 0;
        for (int i = 1; i < n; ++i) {
            const string &a = lista[i - 1];
            const string &b = lista[i];
            size_t lim = min(a.size(), b.size());
            size_t k = 0;
            // comparar por blocos de 8 bytes pode ser micro-otimização,
            // aqui usamos comparação simples e eficiente por caractere
            while (k < lim && a[k] == b[k]) ++k;
            resp += k;
        }

        cout << resp << '\n';
    }
    return 0;
}
