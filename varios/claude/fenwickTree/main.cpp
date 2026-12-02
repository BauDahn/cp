#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Fenwick {
    int n;
    vector<ll> f;

    Fenwick(int n): n(n), f(n + 1, 0) {}

    void add(int i, ll d) {
        for (; i <= n; i += i & -i) f[i] += d;
    }

    ll prefix(int i) {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += f[i];
        return s;
    }

    ll range(int l, int r) {
        return prefix(r) - prefix(l - 1);
    }
};

void solve() {
    int n, q;
    cin >> n >> q;
    
    Fenwick f(n);
    for (int i = 1; i <= n; i++) {
        ll v;
        cin >> v;
        f.add(i, v);
    }

    while (q--) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {

        } else {

        }
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}