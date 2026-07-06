#include <bits/stdc++.h>
using namespace std;

struct Word {
    string_view sv;
    int len;
    int pos;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    string line;
    getline(cin, line); // consome o '\n' após o número

    for (int caseNo = 0; caseNo < n; ++caseNo) {
        getline(cin, line);

        vector<Word> words;
        words.reserve(64);

        const char *data = line.data();
        size_t L = line.size();
        size_t i = 0;
        int pos = 0;

        // Parse manual para pular múltiplos espaços e evitar cópias
        while (i < L) {
            // pular espaços
            while (i < L && data[i] == ' ') ++i;
            if (i >= L) break;
            size_t start = i;
            while (i < L && data[i] != ' ') ++i;
            size_t len = i - start;
            words.push_back(Word{ string_view(data + start, len), (int)len, pos++ });
        }

        sort(words.begin(), words.end(), [](const Word &a, const Word &b) {
            if (a.len != b.len) return a.len > b.len; // comprimento decrescente
            return a.pos < b.pos; // ordem original para empates
        });

        // Impressão
        for (size_t k = 0; k < words.size(); ++k) {
            if (k) cout << ' ';
            cout << words[k].sv;
        }
        cout << '\n';
    }
    return 0;
}
