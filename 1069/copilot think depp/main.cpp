#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    string pedras;
    while (n--) {
        cin >> pedras;
        int open = 0;      // quantidade de '<' não fechadas
        int pares = 0;     // resposta: pares formados "<>"
        for (char c : pedras) {
            if (c == '<') ++open;
            else if (c == '>') {
                if (open > 0) {
                    ++pares;
                    --open;
                }
            }
        }
        cout << pares << '\n';
    }
    return 0;
}
