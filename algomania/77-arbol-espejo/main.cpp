#include <bits/stdc++.h>
using namespace std;

// Que pedazo de mierda de forma de expresar un árbol dani.
// Pésimo enunciado y problema mid.

struct Node {
    int key, left, right;

    void print() {
        cout << "Key: " << key << " Left: " << left << " Right: " << right << endl;
    }
};

bool simetric(int i, int j, vector<Node> &tree) {
    if (i < 0 || j < 0) return i < 0 && j < 0; 
    return ((tree[i].key == tree[j].key) && simetric(tree[i].left, tree[j].right, tree) && simetric(tree[i].right, tree[j].left, tree));
}

void solve() {
    int n;
    cin >> n;

    vector<Node> tree(n);
    for (int i = 0; i < n; i++) {
        cin >> tree[i].key >> tree[i].left >> tree[i].right;
        tree[i].left--;
        tree[i].right--;
    }
    if (simetric(tree[0].left, tree[0].right, tree)) {
        cout << "SI\n";
    } else {
        cout << "NO\n";
    }

}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();

    return 0;
}