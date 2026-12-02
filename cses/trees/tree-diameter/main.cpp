#include <bits/stdc++.h>
using namespace std;


pair<int, int> bfs(int start, const vector<vector<int>>& adj) {
  int n = (int)adj.size() - 1;
  vector<int> dist(n + 1, -1);
  queue<int> q;
  
  int best = start;
  q.push(start); // Meto la raíz
  dist[start] = 0;
  
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    if (dist[u] > dist[best]) best = u;

    for (int v : adj[u]) {
      if (dist[v] == -1) {
        dist[v] = dist[u] + 1;
        q.push(v);
      }
    }
  }

  return {best, dist[best]};
}


void solve() {
  int n; cin >> n;
  
  vector<vector<int>> adj(n + 1);
  for (int i = 0; i < n - 1; i++) {
    int u, v; cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  // Hay dos formas de encontrar el diámetro de un árbol.
  // Voy a resolver el problema de ambas formas para practicar
  // Primero vamos a ir con la versión de doble bfs, luego con el dp
  
  // Ahi obtenemos ya el best
  auto [a, _] = bfs(1, adj);
  auto [b, diam] = bfs(a, adj);

  cout << diam << '\n';
}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  solve();

  return 0;
}
