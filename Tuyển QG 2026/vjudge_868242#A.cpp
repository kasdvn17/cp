#include <bits/stdc++.h>
#define MAXX 200005
using namespace std;

int n, a[MAXX];
vector<pair<int, int>> res;

void add(int x, int y) {
    res.push_back({x, y});
}

void odd() {
    add(1, n);
    add(n + 1, 2 * n);
    add(n / 2 + 1, (n / 2 + 1) + n - 1);
    add(n / 2 + 2, (n / 2 + 2) + n - 1);
    add(1, n);
    add(n + 1, 2 * n);
    add(n / 2 + 1, (n / 2 + 1) + n - 1);
    add(n / 2 + 2, (n / 2 + 2) + n - 1);
    add(1, n);
    add(n + 1, 2 * n);
}

void even() {
    add(1, n);
    add(n + 1, 2 * n);
    add(n / 2 + 1, n + (n / 2));
    add(1, n);
    add(n + 1, 2 * n);
    add(n / 2 + 1, n + (n / 2));
    add(1, n);
    add(n + 1, 2 * n);
}

void solve() {
    res.clear();
    if(n & 1)
        odd();
    else
        even();
    cout << res.size() << "\n";
    for(auto x : res)
        cout << x.first << " " << x.second << "\n";
}

void read() {
    cin >> n;
    for(int i = 1; i <= 2 * n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t;
    cin >> t;
    while(t--) {
        read();
        solve();
    }
}