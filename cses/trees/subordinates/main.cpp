#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n; cin >> n;
  vector<vector<int>> adj(n + 1);
  
  for (int u = 2; u <= n; u++) {
    int v;
    cin >> v;
    adj[v].push_back(u);
  }
  // Cómo podemos hacer para tener el número de subordinados?
  // Quizá lo más práctico sea tirar un dfs épico
  vector<int> sub(n + 1, 0);

  auto dfs = [&](auto&& self, int u) -> int {
    for (int v : adj[u]) {
      sub[u] += self(self, v) + 1;
    }
    return sub[u];
  };

  dfs(dfs, 1);
  for (int s = 1; s <= n; s++) {
    cout << sub[s] << ' ';
  }
  cout << '\n';
}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  solve();

  return 0;
}
