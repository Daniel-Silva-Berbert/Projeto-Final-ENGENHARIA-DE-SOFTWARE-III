#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int casos;
    if (!(cin >> casos)) return 0;

    for (int tc = 0; tc < casos; ++tc) {
        string s;
        cin >> s;

        sort(s.begin(), s.end());          // garante a primeira permutação lexicográfica
        // imprime cada permutação diretamente como string (evita loop char a char)
        do {
            cout << s << '\n';
        } while (next_permutation(s.begin(), s.end()));

        cout << '\n';                      // linha em branco entre instâncias
    }
    return 0;
}
