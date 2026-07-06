#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while ( (cin >> n) && n != 0 ) {
        while (true) {
            int first;
            cin >> first;
            if (first == 0) {
                cout << '\n';
                break;
            }

            vector<int> target(n);
            target[0] = first;
            for (int i = 1; i < n; ++i) cin >> target[i];

            vector<int> st;
            st.reserve(n);
            int next = 1;          // próximo número a empilhar
            bool ok = true;

            for (int i = 0; i < n; ++i) {
                int want = target[i];
                while ( (st.empty() || st.back() != want) && next <= n ) {
                    st.push_back(next++);
                }
                if (!st.empty() && st.back() == want) {
                    st.pop_back();
                } else {
                    ok = false;
                    break;
                }
            }
            cout << (ok ? "Yes\n" : "No\n");
        }
    }
    return 0;
}
