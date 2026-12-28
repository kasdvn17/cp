#include <bits/stdc++.h>
#define MAXX 200005
using namespace std;

int n, k, res, sz[MAXX];
bool spc[MAXX];
vector<int> path[MAXX];

void dfs(int u, int p) {
    sz[u] = spc[u];
    for(auto v : path[u])
        if(v != p)
            dfs(v, u), sz[u] += sz[v];
}

void solve() {
    dfs(1, 0);
    for(int i = 1; i <= n; i++) {
        if(i != 1 && sz[i] > 0 && sz[i] != k) res++;
    }
    cout << res;
}

void read() {
    cin >> n >> k;
    for(int i = 1; i <= k; i++) {
        int v;
        cin >> v;
        spc[v] = true;
    }
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}