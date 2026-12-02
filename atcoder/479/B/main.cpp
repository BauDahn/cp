#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<char> s(n); for (auto& i : s) cin >> i;

    int ans = 0;
    int actual = 0;
    for (int i = 0; i < n; i++) {
        if (s[i] == 'R') {
            actual++;
            ans = max(ans, actual);
        } else {
            actual = 0;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}