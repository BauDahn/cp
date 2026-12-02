#include <bits/stdc++.h>
using namespace std;

void solve() {
  int a;
  vector<int> nums;
  while (cin >> a) nums.push_back(a);

  // Ahí ya cargue todos los números
  map<int, int> dic;
  for (int a : nums) {
    dic[a]++;
  }
  
  // priority_queue<pair<int, int>> pq;
  // for (auto [a, b] : dic) {
  //   if (pq.size() >= 3) {
  //     if ((b > -pq.top().first) || (-b == pq.top().first && a > pq.top().second)) {
  //       // En este caso tengo que meterlo en el heap
  //       pq.pop();
  //       pq.push({-b, a});
  //     }
  //   } else {
  //     cout << "Como pq.size() es " << pq.size() << " vamos a meter el: " << a << " " << b << '\n';
  //     pq.push({-b, a});
  //   }
  // }

  // while (!pq.empty()) {
  //   cout << pq.top().first << ' ' << pq.top().second << '\n';
  //   pq.pop();
  // }
  // Segunda parte del problema: Encontrar los que aparecen lo menos seguido

  priority_queue<pair<int, int>> pq;
  for (auto [a, b] : dic) {
    if (pq.size() >= 3) {
      if ((b < pq.top().first) || (b == pq.top().first && a < pq.top().second)) {
        // En este caso tengo que meterlo en el heap
        pq.pop();
        pq.push({b, a});
      }
    } else {
      cout << "Como pq.size() es " << pq.size() << " vamos a meter el: " << a << " " << b << '\n';
      pq.push({b, a});
    }
  }

  while (!pq.empty()) {
    cout << pq.top().first << ' ' << pq.top().second << '\n';
    pq.pop();
  }


}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  solve();

  return 0;
}
