#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while ( (cin >> n) && n != 0 ) {
        deque<int> q;
        for (int i = 1; i <= n; ++i) q.push_back(i);

        vector<int> discarded;
        discarded.reserve(max(0, n - 1));

        while (q.size() > 1) {
            // descarta o topo
            discarded.push_back(q.front());
            q.pop_front();
            // move o novo topo para o final
            q.push_back(q.front());
            q.pop_front();
        }

        cout << "Discarded cards:";
        if (!discarded.empty()) {
            cout << ' ';
            for (size_t i = 0; i < discarded.size(); ++i) {
                if (i) cout << ", ";
                cout << discarded[i];
            }
        }
        cout << '\n';
        cout << "Remaining card: " << q.front() << '\n';
    }
    return 0;
}
