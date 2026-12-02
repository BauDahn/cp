#include <bits/stdc++.h>
using namespace std;

void solve() {
    int k, n;
    cin >> k >> n;

    string ans = "";
    for (int i = 0; i < n; i++) {
        ans.push_back('a');
    }
    int j = 1;
    for (int i = n; i < k; i++) {
        ans.push_back('a' + j);
        j = (j + 1) % 25;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}