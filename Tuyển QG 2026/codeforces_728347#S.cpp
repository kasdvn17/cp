#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

struct E {
    int u, v, w;
};

int n, m, q, k, tiw;
int timdfs, h[MAXX], tin[MAXX], tout[MAXX], k0d[MAXX];
int up[20][MAXX], mx[20][MAXX];
vector<pair<int, int>> vtv, path[MAXX];
E edges[MAXX];
vector<E> qedges;

struct DSU {
    int n, par[MAXX], sz[MAXX];

    int find(int x) {
        if(x == par[x])
            return x;
        return par[x] = find(par[x]);
    }

    void join(int u, int v) {
        u = find(u), v = find(v);
        if(u == v)
            return;
        if(sz[u] > sz[v])
            swap(u, v);
        par[u] = v;
        sz[v] += sz[u];
    }
} dsu;

void dfs(int u, int p, int w) {
    tin[u] = ++timdfs;
    up[0][u] = p;
    mx[0][u] = w;
    h[u] = h[p] + 1;
    for(auto [v, w] : path[u])
        if(v != p)
            dfs(v, u, w);
    tout[u] = timdfs;
}

int lca(int u, int v) {
    if(h[u] != h[v]) {
        if(h[u] > h[v])
            swap(u, v);
        int diff = h[v] - h[u];
        for(int k = 0; k < 20; k++)
            if(diff >> k & 1)
                v = up[k][v];
    }
    if(u == v)
        return u;
    int lg = __lg(h[u]);
    for(int k = 19; k >= 0; k--)
        if(up[k][u] != up[k][v])
            u = up[k][u], v = up[k][v];
    return up[0][u];
}

int get(int u, int v) {
    if(h[u] > h[v])
        swap(u, v);
    // max canh tu cha u => con v
    int k = __lg(h[v] - h[u]), mxx = 0;
    for(int lg = k; lg >= 0; lg--)
        if((h[v] - h[u]) >> lg & 1)
            mxx = max(mxx, mx[lg][v]), v = up[lg][v];
    return mxx;
}

int dist(int u, int v) {
    return h[u] + h[v] - 2 * h[lca(u, v)];
}

bool cmp(E x, E y) {
    return x.w < y.w;
}

void bvt() {
    // cout << "-- start bvt\n";
    int z = vtv.size();
    for(int i = 1; i < z; i++) {
        int lcc = lca(vtv[i].second, vtv[i - 1].second);
        vtv.push_back({tin[lcc], lcc});
        // cout << vtv[i].second << " " << vtv[i - 1].second << " " << lcc << "\n";
    }
    sort(vtv.begin(), vtv.end());
    vtv.erase(unique(vtv.begin(), vtv.end()), vtv.end());
    for(int i = 1; i < vtv.size(); i++) {
        int lcc = lca(vtv[i].second, vtv[i - 1].second);
        int zz = get(lcc, vtv[i].second);
        qedges.push_back({lcc, vtv[i].second, zz});
    }
    // cout << "-- end bvt\n";
}

void solve() {
    for(int i = 1; i <= n; i++)
        dsu.par[i] = i, dsu.sz[i] = 1;
    sort(edges + 1, edges + m + 1, cmp);
    for(int i = 1; i <= m; i++) {
        if(dsu.find(edges[i].u) == dsu.find(edges[i].v))
            continue;
        dsu.join(edges[i].u, edges[i].v);
        tiw += edges[i].w;
        path[edges[i].u].push_back({edges[i].v, edges[i].w});
        path[edges[i].v].push_back({edges[i].u, edges[i].w});
    }
    dfs(1, 0, 0);
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i <= n; i++) {
            up[lg][i] = up[lg - 1][up[lg - 1][i]];
            mx[lg][i] = max(mx[lg - 1][i], mx[lg - 1][up[lg - 1][i]]);
        }
    while(q--) {
        int k, u, v, ans = tiw;
        cin >> k;
        // cout << "check: " << k << "\n";
        for(int i = 1; i <= k; i++) {
            cin >> u >> v;
            qedges.push_back({u, v, 0});
            vtv.push_back({tin[u], u});
            vtv.push_back({tin[v], v});
            k0d[u] = k0d[v] = true;
        }
        sort(vtv.begin(), vtv.end());
        vtv.erase(unique(vtv.begin(), vtv.end()), vtv.end());
        bvt();
        sort(qedges.begin(), qedges.end(), cmp);
        for(auto [_, u] : vtv)
            dsu.par[u] = u, dsu.sz[u] = 1;
        for(auto [u, v, w] : qedges) {
            if(dsu.find(u) == dsu.find(v))
                ans -= w;
            dsu.join(u, v);
        }
        cout << ans << "\n";
        // reset
        for(auto x : qedges)
            k0d[x.u] = k0d[x.v] = false;//, cout << x.u << " " << x.v << " " << x.w << "\n";
        qedges.clear();
        vtv.clear();
    }
}

void read() {
    cin >> n >> m >> q;
    for(int i = 1; i <= m; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}