#include <bits/stdc++.h>
#define MAXX 300005
using namespace std;

struct E {
    int u, v;
};

int n, root, otherdm, h[MAXX];
bool isdk[MAXX];
int up[20][MAXX];
pair<int, int> par[MAXX];

tuple<int, int, int> pfs[MAXX], sfs[MAXX];
vector<pair<int, int>> path[MAXX];
vector<int> duongkinh;
E edges[MAXX];

void dfs(int u, int p, int ic) {
    h[u] = h[p] + 1;
    up[0][u] = p;
    par[u] = {p, ic};
    for (auto [v, idx] : path[u])
        if (v != p)
            dfs(v, u, idx);
}

int lca(int u, int v) {
    if (h[u] != h[v]) {
        if (h[u] < h[v]) swap(u, v);
        int diff = h[u] - h[v];
        for (int lg = __lg(diff); lg >= 0; lg--)
            if (diff >> lg & 1)
                u = up[lg][u];
    }
    if (u == v) return u;
    for (int lg = __lg(h[u]); lg >= 0; lg--)
        if (up[lg][u] != up[lg][v])
            u = up[lg][u], v = up[lg][v];
    return up[0][u];
}

int dist(int u, int v) {
    return h[u] + h[v] - 2 * h[lca(u, v)];
}

int jump(int u, int k) {
    for (int lg = 0; lg < 20; lg++)
        if (k >> lg & 1)
            u = up[lg][u];
    return u;
}

int cent(int u, int v) {
    int l = lca(u, v);
    int d = h[u] + h[v] - 2 * h[l];
    int half = d / 2;
    if (h[u] - h[l] >= half)
        return jump(u, half);
    return jump(v, d - half);
}

struct DSU {
    int par[MAXX], sz[MAXX], d1[MAXX], d2[MAXX], cdk[MAXX];

    void init() {
        for (int i = 1; i <= n; i++)
            par[i] = i, sz[i] = 1, cdk[i] = 0, d1[i] = d2[i] = i;
    }

    int find_set(int x) {
        if (x == par[x]) return x;
        return par[x] = find_set(par[x]);
    }

    tuple<int, int, int> chk(int u, int v) {
        return {dist(u, v), u, v};
    }

    void join(int u, int v) {
        int _u = find_set(u);
        int _v = find_set(v);
        if (_u == _v) return;
        if (sz[_u] > sz[_v]) swap(_u, _v);

        tuple<int, int, int> res = {0, 0, 0};
        res = max(res, chk(d1[_u], d1[_v]));
        res = max(res, chk(d1[_u], d2[_v]));
        res = max(res, chk(d2[_u], d1[_v]));
        res = max(res, chk(d2[_u], d2[_v]));
        res = max(res, {cdk[_u], d1[_u], d2[_u]});
        res = max(res, {cdk[_v], d1[_v], d2[_v]});

        par[_u] = _v;
        sz[_v] += sz[_u];
        auto [w, x, y] = res;
        cdk[_v] = w;
        d1[_v] = x;
        d2[_v] = y;
    }

    tuple<int, int, int> get_info(int u) {
        int r = find_set(u);
        return {cdk[r], d1[r], d2[r]};
    }
} dsu, tmp;

void solve() {
    dfs(1, 0, 0);
    root = 1;
    for (int i = 1; i <= n; i++)
        if (h[i] > h[root]) root = i;
    dfs(root, 0, 0);
    otherdm = root;
    for (int i = 1; i <= n; i++)
        if (h[i] > h[otherdm]) otherdm = i;
    int res = h[otherdm] - h[root];
    int end_node = otherdm;
    while (otherdm != root) {
        auto [dd, dk] = par[otherdm];
        duongkinh.push_back(dk);
        isdk[dk] = true;
        otherdm = dd;
    }
    reverse(duongkinh.begin(), duongkinh.end());
    for (int lg = 1; lg < 20; lg++)
        for (int i = 1; i <= n; i++)
            up[lg][i] = up[lg - 1][up[lg - 1][i]];
    dsu.init();
    for (int i = 1; i < n; i++) {
        if (!isdk[i])
            dsu.join(edges[i].u, edges[i].v);
    }
    for (int i = 1; i <= n; i++) {
        tmp.par[i] = dsu.par[i];
        tmp.sz[i] = dsu.sz[i];
        tmp.d1[i] = dsu.d1[i];
        tmp.d2[i] = dsu.d2[i];
        tmp.cdk[i] = dsu.cdk[i];
    }
    int k = duongkinh.size();
    pfs[0] = dsu.get_info(root);
    for (int i = 1; i <= k; i++) {
        int idx = duongkinh[i - 1];
        dsu.join(edges[idx].u, edges[idx].v);
        pfs[i] = dsu.get_info(root);
    }
    for (int i = 1; i <= n; i++) {
        dsu.par[i] = tmp.par[i];
        dsu.sz[i] = tmp.sz[i];
        dsu.d1[i] = tmp.d1[i];
        dsu.d2[i] = tmp.d2[i];
        dsu.cdk[i] = tmp.cdk[i];
    }
    sfs[k + 1] = dsu.get_info(end_node);
    for (int i = k; i >= 1; i--) {
        int idx = duongkinh[i - 1];
        dsu.join(edges[idx].u, edges[idx].v);
        sfs[i] = dsu.get_info(end_node);
    }
    int del_idx = 1;
    int add_u = edges[1].u, add_v = edges[1].v;
    for (int i = 0; i < k; i++) {
        auto [dl, u1, v1] = pfs[i];
        auto [dr, u2, v2] = sfs[i + 2];
        int nw = max({dl, dr, (dl + 1) / 2 + (dr + 1) / 2 + 1});
        if (nw < res) {
            res = nw;
            del_idx = duongkinh[i];
            add_u = cent(u1, v1);
            add_v = cent(u2, v2);
        }
    }
    cout << res << "\n";
    cout << edges[del_idx].u << " " << edges[del_idx].v << "\n";
    cout << add_u << " " << add_v << "\n";
}

void read() {
    cin >> n;
    for (int i = 1; i < n; i++) {
        cin >> edges[i].u >> edges[i].v;
        path[edges[i].u].push_back({edges[i].v, i});
        path[edges[i].v].push_back({edges[i].u, i});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}
