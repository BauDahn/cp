#include <bits/stdc++.h>
using namespace std;

int solucion_recursiva(int i, int n) {
    if (i == n) return i;

    return i + solucion_recursiva(i + 1, n);
}

void solve() {
    int n;
    cin >> n;

    cout << solucion_recursiva(1, n) << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}