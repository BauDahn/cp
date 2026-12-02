#include <bits/stdc++.h>
using namespace std;

// Gran problema. Incluso difícil.
// VAYA PUTA MIERDA.

struct Punto {
    long long x, y, r;
};

long long dist(const Punto& a, const Punto& b) {
    long long dx = a.x - b.x;
    long long dy = a.y - b.y;
    return dx * dx + dy * dy;
}

int dfs(int i, vector<vector<int>> &adj, vector<bool>& vis) {
    vis[i] = true;
    int contador = 1;
    for (int j : adj[i]) {
        if (!vis[j]) contador += dfs(j, adj, vis);
    }
    return contador;
}

void solve() {
    int n;
    cin >> n;
    vector<Punto> minas(n);
    for (int i = 0; i < n; i++) {
        cin >> minas[i].x >> minas[i].y >> minas[i].r;
    }

    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            Punto a = minas[i];
            Punto b = minas[j];
            long long distancia = dist(a, b);
            if (distancia <= a.r * a.r) {
                adj[i].push_back(j);
            }
        }
    }

    int ans = 0;
    for (int i = 0; i < n; i++) {
        vector<bool> vis(n, false);
        ans = max(ans, dfs(i, adj, vis));
    }

    cout << ans << '\n';

}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}
