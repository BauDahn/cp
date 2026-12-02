#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n, q; cin >> n >> q;
  vector<vector<int>> t(n + 1);
  for (int i = 2; i < n - 1; i++) {
    int a; cin >> a;
    t[a].push_back(i);
  }
  // Ahí ya tengo todos los datos metidos.
  // Lo que me piden en el problema es hacer lca, de forma optimizada se hace con binary lifting

}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  solve();

  return 0;
}
