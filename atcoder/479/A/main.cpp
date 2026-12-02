#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    int suma = 0;

    for (int i = 0; i < n; i++) {
        int num;
        cin >> num;
        if (!(i & 1)) suma += num; 
    }
    cout << suma << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}