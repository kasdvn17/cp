#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
using namespace std;

int n, m, res, tim, vis[MAXX];
int low[MAXX], num[MAXX];
int par[MAXX], sz[MAXX];
pair<int, int> edges[MAXX];
vector<int> cauu;
vector<pair<int, int>> path[MAXX];

void dfs(int x, int p) {
    int child = 0;
    low[x] = num[x] = ++tim;
    for(auto [v, idx] : path[x]) {
        if(v == p)
            continue;
        if(!num[v]) {
            dfs(v, x);
            low[x] = min(low[x], low[v]);
            if(low[v] == num[v])
                cauu.push_back(idx);
        } else
            low[x] = min(low[x], num[v]);
    }
}

int find_set(int u) {
    if(u == par[u])
        return u;
    return par[u] = find_set(par[u]);
}

void join(int u, int v) {
    u = find_set(u);
    v = find_set(v);
    if(u == v)
        return;
    if(sz[u] > sz[v])
        swap(u, v);
    par[u] = v;
    sz[v] += sz[u];
}

void solve() {
    for(int i = 1; i <= n; i++)
        if(!num[i])
            dfs(i, i);
    for(int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1;
    for(auto idx : cauu)
        join(edges[idx].first, edges[idx].second);
    for(int i = 1; i <= n; i++) {
        int u = find_set(i);
        if(vis[u])
            continue;
        vis[u] = true;
        res += (sz[u] * (sz[u] - 1) / 2) - (sz[u] - 1);
    }
    cout << res;
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        edges[i] = {u, v};
        path[u].push_back({v, i});
        path[v].push_back({u, i});
    }
}

void file() {
    if(fopen("ONECIRCLE.INP", "r")) {
        freopen("ONECIRCLE.INP", "r", stdin);
        freopen("ONECIRCLE.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}