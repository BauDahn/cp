#include <bits/stdc++.h>
using namespace std;

void solve() {
    int m1, t1, m2, t2;
    cin >> m1 >> t1 >> m2 >> t2;

    cout << (((m1 * t1) + (m2 * t2)) / (m1 + m2)) << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}