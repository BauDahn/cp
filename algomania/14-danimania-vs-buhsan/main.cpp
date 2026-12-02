#include <bits/stdc++.h>
using namespace std;

typedef long long ll; // por las dudas que ya nos conocemos

void solve() {
    ll n1, n2, k1;
    cin >> n1 >> n2 >> k1;

    ll sumadani = (k1 + (k1-1)/(n1-1)) * ((pow(3, 10) - 1))/2;
    ll ebogdan = (sumadani-360) / 10 + 1;

    ll k2 = ebogdan - (ebogdan - 1)/n2;

    cout << k2 << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;
    
    while (t--) {
        solve();
    }

    return 0;
}