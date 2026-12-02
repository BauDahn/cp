#include <bits/stdc++.h>
using namespace std;

// Es un poquito mierda mi solución, no sé si entrará.

typedef long long ll;

void solve() {
    ll n, h;
    cin >> n >> h;

    vector<ll> plato(n); for (ll i = 0; i < n; i++) cin >> plato[i];

    ll ans = 0; // Máximo global
    ll suma = plato[0]; // La suma empieza desde el primero
    ll i = 0; // Puntero de la izquierda
    for (ll j = 1; j < n; j++) {
        while ((suma + plato[j] > h) && (i < j)) {
            suma -= plato[i];
            i++;
        }
        // Ya acortamos la ventana desde la izquierda
        if (suma + plato[j] <= h) {
            suma += plato[j];
        } else {
            i = j + 1; // Reinicio el valor de i al actual porque no lo voy a poder meter
        }
        
        ans = max(ans, (j - i) + 1);
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}