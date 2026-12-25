#include <bits/stdc++.h>
#define ll long long
#define MAXX 300001
using namespace std;

struct D {
    int dinh, val;

    bool operator<(const D& other) const {
        if (val != other.val) return val < other.val;
        return dinh > other.dinh;
    }
};

int n, a[MAXX], sz[MAXX], parcent[MAXX];
bool del[MAXX];
int nxt[MAXX], vis[MAXX];
int h[MAXX], up[19][MAXX];
int pos[MAXX];
pair<D, D> dp[MAXX];
ll k;
vector<int> path;

void dfs_lca() {
    int m = 0;
    nxt[m++] = 1;
    vis[1] = 0;
    h[1] = 1;
    up[0][1] = 0;
    for (int i = 0; i < m; i++) {
        int u = nxt[i];
        for (int idx = pos[u]; idx < pos[u + 1]; idx++) {
            int v = path[idx];
            if (v == vis[u]) continue;
            vis[v] = u;
            h[v] = h[u] + 1;
            up[0][v] = u;
            nxt[m++] = v;
        }
    }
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

void calc_sz(int start) {
    int m = 0;
    nxt[m++] = start;
    vis[start] = 0;
    for (int i = 0; i < m; i++) {
        int u = nxt[i];
        sz[u] = 1;
        for (int idx = pos[u]; idx < pos[u + 1]; idx++) {
            int v = path[idx];
            if (v == vis[u] || del[v]) continue;
            vis[v] = u;
            nxt[m++] = v;
        }
    }
    for (int i = m - 1; i >= 1; i--) {
        int u = nxt[i];
        sz[vis[u]] += sz[u];
    }
}

int centroid(int u, int total) {
    while (true) {
        int heavy = 0;
        for (int idx = pos[u]; idx < pos[u + 1]; idx++) {
            int v = path[idx];
            if (v != vis[u] && !del[v] && sz[v] > total / 2) {
                heavy = v;
                break;
            }
        }
        if (!heavy) return u;
        u = heavy;
    }
}

void proc(int u, int p) {
    calc_sz(u);
    int root = centroid(u, sz[u]);
    parcent[root] = p;
    del[root] = 1;
    for (int idx = pos[root]; idx < pos[root + 1]; idx++) {
        int v = path[idx];
        if (!del[v]) proc(v, root);
    }
}

inline int jump(int start, ll& k) {
    int cur = start;
    ll step = 0;
    while (step < k) {
        if (vis[cur]) {
            ll cycl = step - (vis[cur] - 1);
            ll rem = (k - step) % cycl;
            while (rem--) cur = nxt[cur];
            return cur;
        }
        vis[cur] = step + 1;
        cur = nxt[cur];
        step++;
    }
    return cur;
}

void solve() {
    dfs_lca();
    for (int i = 1; i <= n; i++)
        dp[i] = {{0, (int)-2e9}, {0, (int)-2e9}};
    for (int lg = 1; lg < 19; lg++)
        for (int i = 1; i <= n; i++)
            up[lg][i] = up[lg - 1][up[lg - 1][i]];
    proc(1, 0);
    vector<int>().swap(path);

    for (int i = 1; i <= n; i++) {
        int cur = i;
        while (cur != 0) {
            if (a[i] - abs(h[i] - h[cur]) >= dp[cur].second.val) {
                int calced = a[i] - dist(i, cur);
                D dcur = {i, calced};
                if (dp[cur].first < dcur) dp[cur] = {dcur, dp[cur].first};
                else if (dp[cur].second < dcur) dp[cur] = {dp[cur].first, dcur};
            }
            cur = parcent[cur];
        }
    }
    for (int i = 1; i <= n; i++) {
        int cur = i;
        D mxx = {0, (int)-2e9};
        while (cur != 0) {
            D chosen = dp[cur].first;
            if (chosen.dinh == i) chosen = dp[cur].second;
            if (chosen.dinh != 0 && chosen.val - abs(h[i] - h[cur]) >= mxx.val) {
                int nw = chosen.val - dist(i, cur);
                chosen.val = nw;
                if (mxx < chosen) mxx = chosen;
            }
            cur = parcent[cur];
        }
        nxt[i] = mxx.dinh;
    }
    memset(vis, 0, (n + 1) * sizeof(int));
    cout << jump(1, k);
}

void read() {
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        nxt[i] = u;
        vis[i] = v;
        pos[u + 1]++;
        pos[v + 1]++;
    }
    for (int i = 1; i <= n + 1; i++) pos[i] += pos[i - 1];
    path.resize(pos[n + 1]);
    for (int i = 1; i <= n; i++) sz[i] = pos[i];
    for (int i = 1; i < n; i++) {
        int u = nxt[i], v = vis[i];
        path[sz[u]++] = v;
        path[sz[v]++] = u;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    read();
    solve();
}