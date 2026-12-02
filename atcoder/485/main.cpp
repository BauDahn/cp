#include <bits/stdc++.h>
using namespace std;

void solve() {
  int a, b;
  cin >> a >> b;

  if (((a < 0) && (b < 0)) || ((a > 0) && (b > 0))) {
    cout << "YES\n";
    return;
  } 
  cout << "NO\n";
  return;
}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  solve();

  return 0;
}
