#include <bits/stdc++.h>
#define MAXX 200005
using namespace std;

int n, q, res[MAXX], h[MAXX], up[20][MAXX];
bool ok[MAXX];
pair<int, int> qr[MAXX];
vector<int> path[MAXX];
vector<pair<int, int>> queries[MAXX];
pair<int, int> best[MAXX];

void dfs(int u, int p) {
    up[0][u] = p;
    best[u] = {u, 0};
    for(auto v : path[u]) {
        if(v == p)
            continue;
        h[v] = h[u] + 1;
        dfs(v, u);
        int z = best[v].first;
        if(h[z] >= h[best[u].first]) best[u] = {z, best[u].first};
        else if(h[z] >= h[best[u].second]) best[u] = {best[u].first, z};
    }
}

int jump(int u, int k) {
    int mx = __lg(k);
    for(int lg = mx; lg >= 0; lg--)
        if(k >> lg & 1) u = up[lg][u];
    return u;
}

int lca(int u, int v) {
    if(u != v) {
        if(h[u] > h[v])
            swap(u, v);
        int k = h[v] - h[u];
        for(int lg = __lg(k); lg >= 0; lg--)
            if(k >> lg & 1)
                v = up[lg][v];
    }
    if(u == v) return u;
    int kk = __lg(h[u]);
    for(int lg = kk; lg >= 0; lg--)
        if(up[lg][u] != up[lg][v]) u = up[lg][u], v = up[lg][v];
    return up[0][u];
}

int dist(int u, int v) {
    return h[u] + h[v] - 2 * h[lca(u, v)];
}

void dfs2(int u, int p, int best_kc, int idx_kc) {
    int goodchild = 0;
    goodchild = best[u].first;
    int kcgc = h[goodchild] - h[u];
    int kccc = dist(u, idx_kc);
    for(auto [kc, idx] : queries[u]) {
        if(kcgc >= kc) {
            // nhay tu goodchild len tim
            int z = kcgc - kc;
            res[idx] = jump(goodchild, z);
        } else if(h[u] >= kc) {
            // nhay tu u len tim
            res[idx] = jump(u, kc);
        } else if(kccc >= kc) {
            ok[idx] = true;
            // chi con cach nhay tu idx_kc len
            int cha = lca(idx_kc, u);
            int alrhv = h[u] - h[cha];
            int miss = kc - alrhv;
            int jmp = h[idx_kc] - h[cha] - miss;
            res[idx] = jump(idx_kc, jmp);
        } else res[idx] = -1;
    }
    for(auto v : path[u]) {
        if(v == p)
            continue;
        if(best[u].first != best[v].first) {
            int kc1 = h[best[u].first] - h[u];
            if(kc1 >= best_kc) dfs2(v, u, kc1 + 1, best[u].first);
            else dfs2(v, u, best_kc + 1, idx_kc);
        } else {
            // phai lay thang second
            int kc1 = h[best[u].second] - h[u];
            if(kc1 >= best_kc) dfs2(v, u, kc1 + 1, best[u].second);
            else dfs2(v, u, best_kc + 1, idx_kc);
        }
    }
}

void solve() {
    dfs(1, 0);
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i <= n; i++)
            up[lg][i] = up[lg - 1][up[lg - 1][i]];
    dfs2(1, 0, 0, 1);
    for(int i = 1; i <= q; i++) {
        // if(ok[i]) cout << ok[i] << " ";
        // if(res[i] == -1) cout << "-1\n";
        // else if(dist(qr[i].first, res[i]) == qr[i].second) cout << "YES " << res[i] << "\n";
        // else cout << "NO " << res[i] << "\n";
        cout << res[i] << "\n";
    }
}

void read() {
    cin >> n >> q;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
    for(int i = 1; i <= q; i++) {
        int u, k;
        cin >> u >> k;
        qr[i] = {u, k};
        queries[u].push_back({k, i});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}