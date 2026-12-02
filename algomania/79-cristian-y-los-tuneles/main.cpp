#include <bits/stdc++.h>
using namespace std;

/*
¿Cómo saber que un problema es una PUTA mierda?
Opción 1 -> Autor: danimania.
Opción 2 -> Autor: buhsan.
Opción 3 -> Todas son correctas.
*/
// Así de primeras es un bfs sin más. La verdad que un problema bastante bastante penoso y desmotivador
void solve() {
    int n, m;
    cin >> n >> m;

    vector<int> intacta(n + 1);
    for (int i = 1; i <= n; i++) cin >> intacta[i];

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        if (!(intacta[u]) || !(intacta[v])) {
            continue;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Ahora tiro un bfs mediocre y resuelvo y me la comen todos
    int ans = 0;
    vector<bool> visited(n + 1, false);
    visited[1] = true;
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (!(intacta[i])) {
            continue; // Este es el caso que no quiero contar para la respuesta y del que no salen opciones tampoco.
        }
        if (!(visited[i])) {
            ans++;
            q.push(i);
        }
        while (!(q.empty())) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (!(visited[v])) {
                    q.push(v);
                    visited[v] = true;
                }
            }

        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}