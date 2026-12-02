#include <bits/stdc++.h>
using namespace std;

int potencia_mas_cercana(int n, int pot) {
    if (pow(3, pot) > n) {
        return pot - 1;
    }
    return potencia_mas_cercana(n, pot + 1);
}

void solve() {
    int n;
    cin >> n;

    int pot = potencia_mas_cercana(n, 0);
    int limite = pow(3, pot);
    if ((limite <= n) && (n <= (limite * 2))) {
        cout << n + limite << '\n';
    } else {
        cout << 3 * n - 3 * limite << '\n';
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}