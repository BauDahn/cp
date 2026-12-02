#include <bits/stdc++.h>
using namespace std;

void solve() {
    // Suelo resolver en solve por costumbre, se puede hacer todo en main
    int n;
    cin >> n;

    vector<int> a(n);
    // Diferentes opciones
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // for (auto& i) cin >> a[i]; // Más rápido de escribir (menos visual)

    cout << "n: " << n << '\n';
    for (auto& i : a) cout << i << ' '; cout << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}