#include <bits/stdc++.h>
using namespace std;

/*
Ta complicao la verdad...
*/

struct Node {
    char v, next, prev;
};

struct LinkedList {
    Node raiz;
};

void solve() {
    string t;
    cin >> t;
    LinkedList s;
    s.raiz.v = t[0];
    for (char c: s) {
        if (c == '.') continue;
        if (c == 'M') {
            Node actual;
            actual.v = c
            actual.next = s.raiz;
            s.raiz.prev = actual;
        }
        if (c == 'C')
    }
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