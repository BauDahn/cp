#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

void solve() {
    ll n, x;
    cin >> n >> x;

    map<ll, ll> cnt;
    cnt[0] = 1;
    ll p = 0, ans = 0;
    for (int i = 0; i < n; i++) {
        ll a; cin >> a;
        p += a;
        ans += cnt[p - x];
        cnt[p]++;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}