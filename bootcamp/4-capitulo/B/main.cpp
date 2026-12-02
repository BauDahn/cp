#include <bits/stdc++.h>
using namespace std;

int H, W;
vector<string> grid;
vector<vector<bool>> visto;

int dfs(int r, int c, int d) { // r = row || c = column
    if (r < 0 || r >= H || c < 0 || c >= W) return -1; // Casilla fuera del grid
    if (grid[r][c] == '#' || visto[r][c]) return -1; // Obstaculo o ya visitado.
    if (grid[r][c] == 'S') return d; // Salida

    visto[r][c] = true;
    int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
    for (int k = 0; k < 4; k++) {
        int res = dfs(r + dr[k], c + dc[k], d + 1);
        if (res != -1) return res;
    }
    return -1;
}

void solve() {
    cin >> W >> H;
    grid.resize(H);
    for (auto& fila : grid) cin >> fila;
    visto.assign(H, vector<bool>(W, false));


    // Lo que voy a hacer es encontrar primero la entrada y la salida.
    pair<int, int> salida, entrada;
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (grid[i][j] == 'S') {
                salida.first = i;
                salida.second = j;
            } else if (grid[i][j] == 'E') {
                entrada.first = i;
                entrada.second = j;
            }
        }
    }

    cout << dfs(entrada.first, entrada.second, 1) << '\n';

}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}