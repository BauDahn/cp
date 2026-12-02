#include <bits/stdc++.h>
using namespace std;

// Fokus es un fraude. Deberian expulsarlo del core.

void solve() {
    string s;
    cin >> s;
    int mas = 0, menos = 0;
    for (char c : s) {
        if (c == '+') mas++;
        else menos++;
    }

    cout << mas - menos << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}