#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
using namespace std;

struct E {
    int u, v, w;
};

int n, res = 0, a[MAXX];
int d1[MAXX], d2[MAXX], h[MAXX], up[20][MAXX];
pair<int, int> c[MAXX];
E edges[MAXX];
vector<int> path[MAXX];
int cd1, cd2;

void dfs(int u, int p) {
    up[0][u] = p;
    for(auto v : path[u])
        if(v != p) {
            h[v] = h[u] + 1;
            dfs(v, u);
        }
}

int lca(int u, int v) {
    if(h[u] != h[v]) {
        if(h[u] > h[v])
            swap(u, v);
        // h[u] < h[v]
        int diff = h[v] - h[u];
        for(int k = 19; k >= 0; k--)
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

int dist(int u, int v) {
    return h[u] + h[v] - 2 * h[lca(u, v)];
}

void solve() {
    for(int i = 1; i <= n; i++)
        c[i] = {a[i], i};
    sort(c + 1, c + n + 1, greater<pair<int, int>>());
    cd1 = cd2 = c[1].second;
    dfs(1, 0);
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i <= n; i++)
            up[lg][i] = up[lg - 1][up[lg - 1][i]];
    for(int i = 2; i <= n; i++) {
        // cout << c[i].first << " " << c[i].second << "\n";
        int v1 = dist(c[i].second, cd1);
        int v2 = dist(c[i].second, cd2);
        int cur = dist(cd1, cd2);
        if(v1 >= max(v2, cur)) {
            cd2 = c[i].second;
        } else if(v2 > max(v1, cur))
            cd1 = c[i].second;
        res = max(res, c[i].first * max({v1, v2, cur}));
    }
    cout << res;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    for(int i = 1; i < n; i++) {
        cin >> edges[i].u >> edges[i].v;
        edges[i].w = min(a[edges[i].u], a[edges[i].v]);
        path[edges[i].u].push_back(edges[i].v);
        path[edges[i].v].push_back(edges[i].u);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}