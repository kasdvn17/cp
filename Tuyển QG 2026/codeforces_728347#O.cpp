#include <bits/stdc++.h>
#define ll long long
#define MAXX 400005
using namespace std;

int n;
int L[MAXX], R[MAXX], par[MAXX];
ll dp[MAXX];
int up[20][MAXX], h[MAXX], sz[MAXX], del[MAXX];
priority_queue<ll, vector<ll>, greater<ll>> ss[MAXX], sd[MAXX];
vector<int> path[MAXX];
vector<pair<int, int>> events;

void dfs(int u, int p) {
    h[u] = h[p] + 1;
    up[0][u] = p;
    for(auto v : path[u])
        if(v != p)
            dfs(v, u);
}

void dfs2(int u, int p) {
    sz[u] = 1;
    for(auto v : path[u])
        if(v != p && !del[v])
            dfs2(v, u), sz[u] += sz[v];
}

int lca(int u, int v) {
    if (h[u] != h[v]) {
        if (h[u] < h[v]) swap(u, v);
        int diff = h[u] - h[v];
        for (int j = 0; (1 << j) <= diff; j++)
            if (diff >> j & 1) u = up[j][u];
    }
    if (u == v) return u;
    if (h[u] <= 1) return 1;
    for (int j = __lg(h[u]); j >= 0; j--)
        if (up[j][u] != up[j][v]) u = up[j][u], v = up[j][v];
    return up[0][u];
}

int dist(int u, int v) {
    return h[u] + h[v] - 2 * h[lca(u, v)];
}

int centroid(int u, int p, int n) {
    for(auto v : path[u])
        if(v != p && sz[v] > n / 2 && !del[v])
            return centroid(v, u, n);
    return u;
}

void proc(int u, int v) {
    dfs2(u, 0);
    int n = sz[u];
    int root = centroid(u, v, n);
    par[root] = v;
    del[root] = 1;
    for(auto v : path[root])
        if(!del[v]) proc(v, root);
}

bool cmp(pair<int, int> x, pair<int, int> y) {
    if(x.first != y.first) return x.first < y.first;
    return x.second < y.second;
}

void solve() {
    dfs(1, 0);
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i <= n; i++)
            up[lg][i] = up[lg - 1][up[lg - 1][i]];
    if(R[1] > R[n]) {
        for(int i = 1; i <= n; i++) {
            L[i] = -L[i];
            R[i] = -R[i];
            swap(L[i], R[i]);
        }
    }
    for(int i = 1; i <= n; i++) {
        L[i] = max(L[i], L[1]);
        R[i] = min(R[i], R[n]);
        if(L[i] > R[i]) continue;
        events.push_back({L[i], i});
        events.push_back({R[i] + 1, -i});
    }
    proc(1, 0);
    sort(events.begin(), events.end(), cmp);
    for(auto [_, dinh] : events) {
        if(dinh < 0) {
            dinh = -dinh;
            // remove
            // dp[u] + dist(u, v) + 1
            int cur = dinh;
            while(cur != 0) {
                sd[cur].push(dp[dinh] + dist(dinh, cur) + 1);
                cur = par[cur];
            }
        } else {
            // add
            // tim:
            int cur = dinh;
            ll mnn = 1e15;
            while(cur != 0) {
                if(ss[cur].size()) {
                    while(ss[cur].size() && sd[cur].size() && ss[cur].top() == sd[cur].top())
                        ss[cur].pop(), sd[cur].pop();
                }
                if(ss[cur].size())
                    mnn = min(mnn, ss[cur].top() + dist(cur, dinh));
                cur = par[cur];
            }
            cur = dinh;
            dp[dinh] = mnn;
            if(dinh == 1) dp[dinh] = -1;
            // add
            while(cur != 0) {
                ss[cur].push(dp[dinh] + dist(cur, dinh) + 1);
                cur = par[cur];
            }
            // cout << dinh << " " << dp[dinh] << "\n";
        }
    }
    cout << dp[n];
}

void read() {
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
    for(int i = 1; i <= n; i++)
        cin >> L[i] >> R[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}