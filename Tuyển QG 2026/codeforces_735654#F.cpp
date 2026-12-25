#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

struct E {
    int u, v, w;
};

int n, m;
int par[MAXX], sz[MAXX], h[MAXX];
int up[20][MAXX], mx[20][MAXX];
vector<pair<int, int>> adj[MAXX];
vector<pair<int, int>> ori[MAXX];
E edges[MAXX];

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

bool cmp(E x, E y) {
    return x.w < y.w;
}

void dfs(int u, int p, int w) {
    h[u] = h[p] + 1;
    up[0][u] = p;
    mx[0][u] = w;
    for(auto [v, w] : adj[u])
        if(v != p)
            dfs(v, u, w);
}

int lca(int u, int v) {
    if(h[u] != h[v]) {
        if(h[u] > h[v])
            swap(u, v);
        int diff = h[v] - h[u];
        for(int k = __lg(diff); k >= 0; k--)
            if(diff >> k & 1)
                v = up[k][v];
    }
    if(u == v)
        return u;
    for(int k = 19; k >= 0; k--)
        if(up[k][u] != up[k][v])
            u = up[k][u], v = up[k][v];
    return up[0][u];
}

int jumpMx(int u, int k) {
    int cur = 0;
    for(int j = __lg(k); j >= 0; j--)
        if(k >> j & 1)
            cur = max(cur, mx[j][u]), u = up[j][u];
    return cur;
}

void solve() {
    sort(edges + 1, edges + m + 1, cmp);
    for(int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1;
    for(int i = 1; i <= m; i++) {
        auto [u, v, w] = edges[i];
        if(find_set(u) == find_set(v))
            continue;
        join(u, v);
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        // cout << "edge: " << u << " " << v << " " << w << "\n";
    }
    dfs(1, 0, 0);
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i <= n; i++) {
            up[lg][i] = up[lg - 1][up[lg - 1][i]];
            mx[lg][i] = max(mx[lg - 1][i], mx[lg - 1][up[lg - 1][i]]);
        }
    for(int i = 1; i <= n; i++) {
        // cout << "check: " << i << "\n";
        pair<int, int> curans = {0, 0};
        for(auto [j, w] : ori[i]) {
            int z = lca(i, j);
            int zz = max(jumpMx(i, h[i] - h[z]), jumpMx(j, h[j] - h[z]));
            // cout << "hel: " << j << " " << z << " " << zz << "\n";
            if(curans.first < zz || (curans.first == zz && curans.second > j))
                curans = {zz, j};
        }
        cout << curans.second << " ";
    }
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        ori[edges[i].u].push_back({edges[i].v, edges[i].w});
        ori[edges[i].v].push_back({edges[i].u, edges[i].w});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}