#include <bits/stdc++.h>
using namespace std;

int movimientos(string& m) {
  unordered_map<char, char> proximo = {{'r', 'o'}, {'o', 'y'}, {'y', 'g'}, {'g', 'b'}, {'b', 'v'}, {'v', 'r'}};

  char actual = 'r';
  int movimientos = 0;
  string res = "";
  res.push_back(actual);
  for (char c : m) {
    // Por cada movimiento veo que va pasando
    if (actual == c) {
      movimientos += 6;
      continue;
    }
    while (actual != c) {
      actual = proximo[actual];
      res.push_back(actual);
      movimientos++;
    }
  }
  return movimientos;
}

void solve() {
  string m; cin >> m;
  int cantidad = movimientos(m);
  cout << "Con la primer string se hacen: " << cantidad << " movimientos.\n";  
   // Segunda parte del problema. Dada la string s, la ordeno y devuelvo distancia máxima.
  unordered_map<char, int> freq;
  for (char c : m) freq[c]++;
  string objetivo = "";
  while (freq['r'] != 0) {
    objetivo.push_back('r');
    freq['r']--;
  }
  while (freq['v'] != 0){
    objetivo.push_back('v');
    freq['v']--;
  } 
  while (freq['b'] != 0){
    objetivo.push_back('b');
    freq['b']--;
  } 
  while (freq['g'] != 0){
    objetivo.push_back('g');
    freq['g']--;
  } 
  while (freq['y'] != 0){
    objetivo.push_back('y');
    freq['y']--;
  } 
  while (freq['o'] != 0){
    objetivo.push_back('o');
    freq['o']--;
  }

  cout << "La string objetivo sale como: " << objetivo << '\n';
  int nueva_cantidad = movimientos(objetivo);
  cout << "Con la nueva string se hacen: " << nueva_cantidad << " movimientos.\n";
}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  solve();

  return 0;
}
