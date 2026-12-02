#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> rotar(vector<vector<int>>& grid) {
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<int>> nuevo_grid(m, vector<int> (n))
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            nuevo_grid[i][j] = grid[n - 1 - j][i];
        }
    }
    return true;
}

bool vuelta(vector<vector<int>>& grid) {
    // Esta es una función que le pega la vuelta al grid sobre si mismo y devuelve si se cumple o no la regla.
}

void solve() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> grid(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) cin >> grid[i][j];
    }

    int ans = 1; // La posición inicial siempre es posible
    if (vuelta(grid)) ans++; // Si se le puede dar la vuelta y seguir igual

    // Voy a dividir el problema en dos casos: Cuadrados y Rectángulos
    if (n == m) {

    } else {
        for (int i = 0; i < 4; i++) {

        }
    }


}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}