#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// Vacía la cola y la imprime ordenada de menor a mayor
void imprimir(priority_queue<ll>& pq) {
    vector<ll> res;
    while (!pq.empty()) {
        res.push_back(pq.top());
        pq.pop();
    }
    reverse(res.begin(), res.end());
    for (size_t i = 0; i < res.size(); i++) {
        if (i) cout << ' ';
        cout << res[i];
    }
    cout << '\n';
}

void solve() {
    int n;
    ll k;
    cin >> n >> k;

    ll suma = 0;
    vector<ll> l(n);
    for (int i = 0; i < n; i++) {
        cin >> l[i];
        suma += l[i];
    }

    priority_queue<ll> pq(l.begin(), l.end());

    // Caso base: ya cumple de entrada
    if (suma < k) {
        imprimir(pq);
        return;
    }

    // pref[i] = suma de los primeros i "curr" (sumas de los tres mayores)
    vector<ll> pref;
    pref.push_back(0);

    while (pq.size() >= 3) {
        ll a = pq.top(); pq.pop();
        ll b = pq.top(); pq.pop();
        ll c = pq.top(); pq.pop();

        ll curr = a + b + c;
        suma -= curr;
        pref.push_back(pref.back() + curr);

        // Consulta interactiva: mando m = cantidad de curr guardados en pref
        cout << pref.size() - 1 << endl;
        int li, ri;
        cin >> li >> ri;

        ll nuevo = pref[ri] - pref[li - 1];
        pq.push(nuevo);
        suma += nuevo;

        if (suma < k) {
            imprimir(pq);
            return;
        }
    }

    cout << "IMPOSSIBLE\n";
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}
