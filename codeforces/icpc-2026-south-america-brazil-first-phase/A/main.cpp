#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> compra(n, 0), venta(n, 0);
    for (int i = 0; i < n; i++) {
        int c, v;
        cin >> c >> v;
        compra[i] = (((i > 0) ? compra[i - 1] : 0) + c);
        venta[i] = (((i > 0) ? venta[i - 1] : 0) + v);
    }
    // for (int i : compra) {
    //     cout << i << ' ';
    // }
    // cout << '\n';

    int q;
    cin >> q;
    for (int i = 0; i < q; i++) {
        int profundidad;
        cin >> profundidad;
        if (compra[profundidad - 1] > venta[profundidad - 1]) cout << "COMPRA\n";
        else if (compra[profundidad - 1] == venta[profundidad - 1]) cout << "NEUTRO\n";
        else cout << "VENDA\n";
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}