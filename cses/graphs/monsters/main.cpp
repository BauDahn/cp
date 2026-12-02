#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<string> grid(n);

    pair<int, int> inicio;
    queue<pair<int, int>> a;
    queue<pair<int, int>> q;
    vector<vector<int>> da(n, vector<int> (m , INT_MAX));
    vector<vector<int>> dm(n, vector<int> (m, INT_MAX));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char c;
            cin >> c;
            grid[i].push_back(c);
            if (c == 'A') {
                a.push({i, j});
                inicio.first = i;
                inicio.second = j;
                da[i][j] = 0;
            }
            if (c == 'M') {
                q.push({i, j});
                dm[i][j] = 0;
            }
        }
    }

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    char dc[] = {'U', 'D', 'L', 'R'};
    // Ahora voy a tirar un bfs para llenar el grid de dm (distancia monstruos)
    while (!(q.empty())) {
        // Mientras no esté vacía la cola
        auto [x, y] = q.front();
        q.pop();
        int dist = dm[x][y];
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (grid[nx][ny] == '#') continue;

            if (dist + 1 < dm[nx][ny]) {
                dm[nx][ny] = dist + 1;
                q.push({nx, ny});
            }
        }
    }

    // Ya hecho el primer bfs, ahora tiramos un bfs desde la posición inicial y vemos si hay solución
    vector<vector<int>> from(n, vector<int> (m, -1));
    vector<char> path;
    while (!(a.empty())) {
        auto [x, y] = a.front();
        a.pop();
        // Podemos comprobar acá si la casilla actual es una salida
        if (x == 0 || x == n - 1 || y == 0 || y == m - 1) {
            // Ya tenemos el final, así que queda reconstruir el camino
            while (make_pair(x, y) != inicio) {
                int k = from[x][y];
                path.push_back(dc[k]);
                x -= dx[k];
                y -= dy[k];
            }
            reverse(path.begin(), path.end());
            cout << "YES\n" << path.size() << "\n";
            for (char c: path) cout << c;
            cout << '\n';
            return;
        }
        int dist = da[x][y];

        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (grid[nx][ny] == '#') continue;
                
            if (dist + 1 < da[nx][ny] && dist + 1 < dm[nx][ny]) {
                da[nx][ny] = dist + 1;
                from[nx][ny] = k;
                a.push({nx, ny});
            }
        }
    }
    cout << "NO\n";
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}