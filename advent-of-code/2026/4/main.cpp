#include <bits/stdc++.h>
using namespace std;

bool ok(string& s, int i, int j) {
  // Es una función que me hice para comprobar que vaya todo ok para un indice y un salto
  // Me está dando problemas con strings como ??b???, porque me da 2, en vez de 1. Eso es que hay un problema acá.
  // El problema es que me falta ver que aunque ? y b son distintos, deberia tomarse como 1 solo
  char primer_color = '?';
  int n = s.size();
  while (i < n) {
    if (s[i] == '?') {
      i += j;
      continue;
    }
    if (primer_color == '?') primer_color = s[i];
    else if (s[i] != primer_color) return false;
    i += j;
  }
  return true;
}

void solve() {
  // Está cerca de poder ser resuelto con KMP, pero no funciona por los '?'. Así que hay que plantearlo de otra forma
  // int ans = 1;
  // // Jueguito de restos no? Jo jo jo
  // // Ojito, no sirve la binary search on answer en este problema, tiene que ser lineal si o si creo
  // int i = 0;
  // while (i < ans) {
  //   if (!ok(s, i, ans)) {
  //     // Si con esto no se puede entonces hay que volver a probar
  //     i = 0;
  //     ans++;
  //     continue; // Para esquivar el i++ que puse abajo xd
  //   }
  //   i++;
  // }
  // cout << "Caso: " << s << " Devuelve: " << ans << '\n';
  // return ans;
  //
  //
  // Para la segunda parte del problema hay que sacar los saltos de linea y poner el periodo. Puedo usar lo mismo que estaba usando antes, solo tengo que procesar la string
  // Para eso lo que voy a hacer es crear una super string
  string super_s = "";
  string s;
  while (cin >> s) {
    for (char c : s) {
      super_s.push_back(c);
    }
  }
  // Así me armo la super string, ahora la proceso nada más, con el código de antes
  int ans = 1;
  int i = 0;
  while (i < ans) {
    if (!ok(super_s, i, ans)) {
      // Si con esto no se puede entonces hay que volver a probar
      i = 0;
      ans++;
      continue; // Para esquivar el i++ que puse abajo xd
    }
    i++;
  }
  cout << "Con la nueva super string, la respuesta sale: " << ans << '\n';
}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  // long long ans = 0;
  // string s;
  // while (cin >> s) {
  //   ans += solve(s);
  // }
  //
  // cout << ans << '\n';
  //
  // Para la segunda parte del problema solo voy a usar solve sin nada

  solve();

  return 0;
}
