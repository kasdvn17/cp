#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
using namespace std;

int n, res, col[MAXX];
vector<pair<int, int>> path[MAXX];

void dfs(int u, int p, int colr) {
    int cur = 0;
    for(auto v : path[u]) {
        if(v.first == p)
            continue;
        cur++;
        if(cur == colr) cur++;
        col[v.second] = cur;
        dfs(v.first, u, cur);
    }
}

void solve() {
    dfs(1, 0, 0);
    cout << res << "\n";
    for(int i = 1; i < n; i++)
        cout << col[i] << "\n";
}

void read() {
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back({v, i});
        path[v].push_back({u, i});
        res = max({res, (int)path[u].size(), (int)path[v].size()});
    }
}

void file() {
    if(fopen("TASK.INP", "r")) {
        freopen("TASK.INP", "r", stdin);
        freopen("TASK.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}