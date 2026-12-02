#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

void solve() {
    int n;
    cin >> n;

    vector<int> c(n), k(n);
    ll suma = 0;
    for (int i = 0; i < n; i++) {
        cin >> c[i];
        suma += c[i];
    }

    for (int i = 0; i < n; i++) {
        cin >> k[i];
        if (k[i] > c[i]) {
            cout << -1 << '\n';
            return;
        }
    }
    // Una vez metiditos los datos me quiero quedar con el nayor j
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        ans = max(ans, suma - c[i] + k[i]);
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}