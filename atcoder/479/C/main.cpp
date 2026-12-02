#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

void solve() {
    int n;
    int w;
    cin >> n >> w;

    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].first >> a[i].second;
    }
    // Puede agarrar todos los platos que quiera pero sin repetir.
    // Se puede resolver por bruteforce probando combinaciones
    ll ans = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        ll peso = 0, sabor = 0;
        for (int j = 0; j < n; j++) {
            if (mask >> j & 1) {
                peso += a[j].second;
                sabor += a[j].first;
            }
        }
        if (peso <= w) ans = max(ans, sabor);
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}