#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    bool first = false;
    array<int, 256> freq;

    while (getline(cin, s)) {
        freq.fill(0);

        if (first) cout << '\n';
        else first = true;

        for (unsigned char c : s) ++freq[c];

        vector<pair<int,int>> items;
        items.reserve(256);
        for (int c = 0; c < 256; ++c) {
            if (freq[c] > 0) items.emplace_back(freq[c], c);
        }

        sort(items.begin(), items.end(), [](const pair<int,int>& a, const pair<int,int>& b) {
            if (a.first != b.first) return a.first > b.first;   // frequência decrescente
            return a.second > b.second;                         // ASCII decrescente
        });

        for (const auto &p : items) {
            cout << p.second << ' ' << p.first << '\n';
        }
    }
    return 0;
}
