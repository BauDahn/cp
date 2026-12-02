#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct segTree {
    int n;
    vector<ll> t;

    segTree(const vector<ll>& a) : n(a.size()), t(4 * a.size()) {
        build(1, 0, n - 1, a);
    }

    void update(int pos, ll v) { update(1, 0, n - 1, pos, v); }
    ll query(int l, int r) { return query(1, 0, n - 1, l, r); }

    void build(int nodo, int l, int r, const vector<ll>& a) {
        if (l == r) {
            t[nodo] = a[l];
            return;
        }
        int m = (l + r) / 2;
        build(2 * nodo, l, m, a);
        build(2 * nodo + 1, m + 1, r, a);
        t[nodo] = t[2 * nodo] + t[2 * nodo + 1];
    }
    
    void update(int nodo, int l, int r, int pos, ll v) {
        if (l == r) {
            t[nodo] = v;
            return;
        }

        int m = (l + r) / 2;
        if (pos <= m) update(nodo * 2, l, m, pos, v);
        else update(nodo * 2 + 1, m + 1, r, pos, v);
        t[nodo] = t[2 * nodo] + t[2 * nodo + 1]; // En esta vuelta vamos recalculando el árbol
    }   

    ll query(int nodo, int l, int r, int ql, int qr) {
        if (qr < l || ql > r) return 0;
        if (ql <= l && r <= qr) return t[nodo];

        int m = (l + r) / 2;
        return query(2 * nodo, l, m, ql, qr) + query(2 * nodo + 1, m + 1, r, ql, qr);
    }
};

void solve() {
    int n, q;
    cin >> n >> q;

    vector<ll> a(n); for (int i = 0; i < n; i++) cin >> a[i];

    segTree segtree(a);

    while (q--) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {
            int i;
            ll v;
            cin >> i >> v;
            segtree.update(i - 1, v);
        } else {
            int l, r;
            cin >> l >> r;
            cout << segtree.query(l - 1, r - 1) << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}