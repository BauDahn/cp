#include <bits/stdc++.h>
using namespace std;

void solve() {
  // la verdad que no veo clara la solución
  // Pienso en recorrer de izquierda a derecha y de arriba a abajo toda la matriz
  // Luego si encuentro un # lanzar algo parecido a un dfs para encontrar cuadrados o algo así.

  vector<string> b;
  string s;
  while (cin >> s) {
    b.push_back(s);
  }
  int n = b.size();
  int m = b[0].size();
  int cuadrados = 0;
  // Con eso ya tenemos el número de filas y columnas
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (b[i][j] == '#') {
        int k = j +  1;
        while (k < m) {
          if (b[i][k] == '#') {
            int ancho = i + (k - j);
            if ((ancho < n) && (b[ancho][j] == '#') && (b[ancho][k] == '#')) {
              // Encontramos un cuadrado
              // cout << "Encontramos un cuadrado nuevo en las siguientes casillas:\n";
              // cout << i << " " << j << '\n';
              // cout << i << " " << k << '\n';
              // cout << ancho << " " << j << " En esa posicion hay: " << b[ancho][j] << '\n';
              // cout << ancho << " " << k << '\n';
              cuadrados++;
            }
          }
          k++;
        } 
      }
    }
  }
    
  // Me voy a crear una función para comprobar que la casilla exista y que sea un # para asi después voy más rápido
  auto ok = [&](int i, int j) {
    return i >= 0 && i < n && j >= 0 && j < m && b[i][j] == '#';
  };

  // Hace falta volver a pensar el código para la parte dos del problema xd
  int rotaciones = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (!ok(i, j)) continue;
      for (int x = 0; x < n; x++) {
        for (int y = 0; y < m; y++) {
          if (!ok(x, y)) continue;
          int dx = x - i;
          int dy = y - j;
          if (dx == 0 || dy == 0) continue; // Esto ya lo conté en los cuadraditos
          if (ok(x + dy, y - dx) && ok(i + dy, j - dx)) {
            rotaciones++;
          }
        }
      }
    }
  }

  cout << "El número de cuadraditos es: " << cuadrados << '\n';
  cout << "El número de rotaditos es: " << rotaciones/4 << '\n';
  cout << "El número total de cositas es: " << cuadrados + rotaciones/4 << '\n';
}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  solve();

  return 0;
}
