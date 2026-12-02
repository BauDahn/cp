#include <bits/stdc++.h>
using namespace std;

// Creo que deberiamos hacer que danimania dimita como presidente. No me gusta.

void solve() {
    int n;
    string s;
    cin >> n;
    cin >> s;
    string ans = "";

    unordered_set<char> vocales = {'a', 'A', 'e', 'E', 'i', 'I', 'o', 'O', 'u', 'U'};
    for (char c : s) {
        auto it = vocales.find(c);
        if (it == vocales.end()) {
            ans += c;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}