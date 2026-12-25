#include <bits/stdc++.h>
#define ll long long
#define MAXX 400005
using namespace std;

int n;
int L[MAXX], R[MAXX], par[MAXX];
ll dp[MAXX];
int h[MAXX], sz[MAXX], del[MAXX];
int timdfs, tin[MAXX], eul[MAXX];
int sp[20][MAXX];
priority_queue<ll, vector<ll>, greater<ll>> ss[MAXX], sd[MAXX];
vector<int> path[MAXX];
pair<int, int> events[MAXX];

void dfs(int u, int p) {
    h[u] = h[p] + 1;
    tin[u] = ++timdfs;
    eul[timdfs] = u;
    for(auto v : path[u]) {
        if(v == p)
            continue;
        dfs(v, u);
        tin[u] = ++timdfs;
        eul[timdfs] = u;
    }
}

void dfs2(int u, int p) {
    sz[u] = 1;
    for(auto v : path[u])
        if(v != p && !del[v])
            dfs2(v, u), sz[u] += sz[v];
}

int centroid(int u, int p, int n) {
    for(auto v : path[u])
        if(v != p && sz[v] > n / 2 && !del[v])
            return centroid(v, u, n);
    return u;
}

int queryMin(int l, int r) {
    int lg = __lg(r - l + 1);
    int lft = sp[lg][l], rig = sp[lg][r - (1 << lg) + 1];
    if(h[lft] < h[rig]) return lft;
    return rig;
}

int lca(int u, int v) {
    if(tin[u] > tin[v]) swap(u, v);
    return queryMin(tin[u], tin[v]);
}

int dist(int u, int v) {
    return h[u] + h[v] - 2 * h[lca(u, v)];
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
    for(int i = 1; i <= timdfs; i++)
        sp[0][i] = eul[i];
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i + (1 << lg) - 1 <= timdfs; i++) {
            int lft = sp[lg - 1][i], rig = sp[lg - 1][i + (1 << (lg - 1))];
            if(h[lft] < h[rig]) sp[lg][i] = lft;
            else sp[lg][i] = rig;
        }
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
        events[i] = {L[i], i};
        events[n + i] = {R[i] + 1, -i};
    }
    proc(1, 0);
    sort(events + 1, events + 2 * n + 1);
    for(int __ = 1; __ <= 2 * n; __++) {
        int dinh = events[__].second;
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
            cur = dinh, dp[dinh] = mnn;
            if(dinh == 1) dp[dinh] = -1;
            // add
            while(cur != 0) {
                ss[cur].push(dp[dinh] + dist(cur, dinh) + 1);
                cur = par[cur];
            }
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