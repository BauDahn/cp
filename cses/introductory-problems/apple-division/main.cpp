#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll division_manzanas(int idx, ll suma1, ll suma2, vector<ll>& a, int n) {
    if (idx == n) {return abs(suma1 - suma2); }

    return min(division_manzanas(idx + 1, suma1 + a[idx], suma2, a, n), division_manzanas(idx + 1, suma1, suma2 + a[idx], a, n));
}

ll bitmask_solution(vector<ll>& a, int n) {
    ll ans = LLONG_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        ll suma1 = 0;
        ll suma2 = 0;

        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                suma1 += a[i];
            } else {
                suma2 += a[i];
            }
        }

        ans = min(ans, abs(suma1 - suma2));
    }

    return ans;
}

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n); for (auto& i : a) cin >> i;
    
    // Primer solución: cout << division_manzanas(0, 0, 0, a, n) << '\n';

    // Segunda solución: BitMasking!! cout << bitmask_solution(a, n) << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}