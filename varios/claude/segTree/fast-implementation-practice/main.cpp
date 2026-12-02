#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct segTree {
    int n;
    vector<ll> t;

    segTree(const vector<ll>& a) : n(a.size()), t(4 * a.size()) {
        build(1, 0, n - 1, a);
    }
    void update(int i, ll v) { update(1, i, 0, n - 1, v); }
    ll query(int l, int r) { return query(1, 0, n - 1, l, r); }

    void build(int nodo, int l, int r, const vector<ll>& a) {
        if (l == r) {
            t[nodo] = a[l];
            return; // Este es el final del camino en el segTree.
        }

        int m = (l + r) / 2;
        build(2 * nodo, l, m, a);
        build(2 * nodo + 1, m + 1, r, a);
        t[nodo] = t[2 * nodo] + t[2 * nodo + 1];
    }

    void update(int nodo, int pos, int l, int r, ll v) {
        if (l == r) {
            t[nodo] = v; // Este es el nodo que hay que cambiar
            return;
        }

        int m = (l + r) / 2;
        if (pos <= m) {
            update(2 * nodo, pos, l, m, v);
        } else {
            update(2 * nodo + 1, pos, m + 1, r, v);
        }
        t[nodo] = t[2 * nodo] + t[2 * nodo + 1];
    }

    ll query(int nodo, int l, int r, int ql, int qr) {
        if (l > qr || r < ql) return 0;
        if (l >= ql && r <= qr) return t[nodo];

        int m = (l + r) / 2;
        return query(2 * nodo, l, m, ql, qr) + query(2 * nodo + 1, m + 1, r, ql, qr);
    }
};

void solve() {
    int n, q;
    cin >> n >> q;

    vector<ll> a(n); for (auto& i : a) cin >> i;

    segTree st(a);

    while (q--) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {
            int i;
            ll v;
            cin >> i >> v;
            st.update(i - 1, v);
        } else {
            int l, r;
            cin >> l >> r;
            cout << st.query(l - 1, r - 1) << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}