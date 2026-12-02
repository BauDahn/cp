#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    unordered_map<string, int> tasks;
    vector<string> pickups;
    for (int i = 0; i < n; i++) {
        string type, object;
        cin >> type >> object;
        if (type == "pickup") {
            pickups.push_back(object);
            if (tasks[object] != 0) {
                cout << "no\n";
                return;
            } 
            tasks[object]++;
        } else {
            if (tasks[object] != 1) {
                cout << "no\n";
                return;
            }
            tasks[object]++;
        }
    }
    for (string c : pickups) {
        if (tasks[c] == 1) {
            cout << "no\n";
            return;
        }
    }
    cout << "yes\n";
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}