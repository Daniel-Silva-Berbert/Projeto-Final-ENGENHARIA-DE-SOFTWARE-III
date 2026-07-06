#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    while (cin >> s) {
        int balance = 0;
        bool ok = true;
        for (char c : s) {
            if (c == '(') ++balance;
            else if (c == ')') --balance;
            if (balance < 0) { // fechamento sem abertura correspondente
                ok = false;
                break;
            }
        }
        if (ok && balance == 0) cout << "correct\n";
        else cout << "incorrect\n";
    }
    return 0;
}
