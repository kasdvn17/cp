#include <bits/stdc++.h>
#define ll long long
#define MAXX 200005
#define MAX2 400005
using namespace std;

struct Q {
    int u, v, idx;
};

int n, q, a[MAXX];
int timdfs, tin[MAXX], tout[MAXX], h[MAXX], up[20][MAXX], upen[20][MAXX];
ll ans[MAX2], dp[MAXX]; // tong khoang cach tinh toi hien tai
int seg[4 * MAXX], lazy[4 * MAXX]; // luu depth lon nhat
vector<int> path[MAXX], vcols[MAXX];
vector<Q> queries[MAXX];

inline ll calc_empty(ll len) {
    if (len <= 0) return 0;
    return len * (len + 1) / 2;
}

void fix(int idx, int l, int r) {
    if(lazy[idx] == -1)
        return;
    seg[idx] = lazy[idx];
    if(l != r) {
        lazy[2 * idx] = lazy[idx];
        lazy[2 * idx + 1] = lazy[idx];
    }
    lazy[idx] = -1;
}

void update(int idx, int l, int r, int s, int e, int mxx) {
    // mxx tang dan
    fix(idx, l, r);
    if(l > e || r < s)
        return;
    if(l >= s && r <= e) {
        lazy[idx] = mxx;
        fix(idx, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, s, e, mxx);
    update(2 * idx + 1, mid + 1, r, s, e, mxx);
    seg[idx] = max(seg[2 * idx], seg[2 * idx + 1]);
}

int query(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s)
        return 0;
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return max(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void dfs(int x, int p) {
    up[0][x] = p;
    h[x] = h[p] + 1;
    tin[x] = ++timdfs;
    for(auto v : path[x])
        if(v != p)
            dfs(v, x);
    tout[x] = timdfs;
}

int lca(int u, int v) {
    if(h[u] != h[v]) {
        if(h[u] < h[v])
            swap(u, v);
        int diff = h[u] - h[v];
        for(int k = 19; k >= 0; k--)
            if(diff >> k & 1)
                u = up[k][u];
    }
    if(u == v)
        return u;
    int lg = __lg(h[u]);
    for(int k = lg; k >= 0; k--)
        if(up[k][u] != up[k][v])
            u = up[k][u], v = up[k][v];
    return up[0][u];
}

int jump(int u, int k) {
    if(k <= 0) return u;
    int vv = __lg(k);
    for(int lg = vv; lg >= 0; lg--)
        if(k >> lg & 1)
            u = up[lg][u];
    return u;
}

bool cmp_cols(int x, int y) {
    return h[x] < h[y];
}

int fgn(int con) {
    int v = query(1, 1, n, tin[con], tin[con]);
    if(v == 0) return 0;
    int neednhay = h[con] - v;
    con = jump(con, neednhay);
    return con;
}

int fth(int con, int lim, int min_dep) {
    // tim to tien u xa nhat cua con nam trong subtree lim dang bat
    con = fgn(con);
    if(con == 0 || h[con] < min_dep) return 0;
    for(int lg = 19; lg >= 0; lg--) {
        int cha = upen[lg][con];
        if(cha != 0 && h[cha] >= min_dep)
            con = cha;
    }
    return con;
}

void handle(int color) {
    sort(vcols[color].begin(), vcols[color].end(), cmp_cols);
    for(auto x : vcols[color]) {
        // tim thang cha gan nhat tren duong di tu 1 => x da duoc bat
        // goi do la y: tin[y] <= tin[x] <= tout[y]
        int curdep = h[x];
        int cgn = query(1, 1, n, tin[x], tin[x]);
        if(cgn != 0) {
            // x la thang dau tien
            int cannhay = curdep - cgn;
            int tar = jump(x, cannhay);
            int dis = curdep - cgn - 1;
            ll totthem = calc_empty(dis);
            dp[x] = dp[tar] + totthem;
            upen[0][x] = tar;
            for(int lg = 1; lg < 20; lg++)
                upen[lg][x] = upen[lg - 1][upen[lg - 1][x]];
        } else {
            dp[x] = 0;
        }
        update(1, 1, n, tin[x], tout[x], curdep);
        // curdep tang dan nen k phai segtree beats
    }
    for(auto [u, v, idx] : queries[color]) {
        int lc = lca(u, v);
        ll len_path = (ll)h[u] + h[v] - 2LL * h[lc] + 1;
        ll tot_all = calc_empty(len_path);

        int ugn = fgn(u), vgn = fgn(v);
        bool u_has = (ugn != 0 && h[ugn] >= h[lc]);
        bool v_has = (vgn != 0 && h[vgn] >= h[lc]);
        if(!u_has && !v_has) {
            ans[idx] = 0;
            continue;
        }
        ll empty_tot = 0;
        if(query(1, 1, n, tin[lc], tin[lc]) == h[lc]) {
            // lca cung bat
            if(u_has) {
                int u1 = fth(u, lc, h[lc]);
                empty_tot += calc_empty(h[u] - h[ugn]);
                empty_tot += dp[ugn] - dp[u1];
                if(u1 != lc) empty_tot += calc_empty(h[u1] - h[lc] - 1);
            } else {
                empty_tot += calc_empty(h[u] - h[lc]);
            }
            if(v_has) {
                int v1 = fth(v, lc, h[lc]);
                empty_tot += calc_empty(h[v] - h[vgn]);
                empty_tot += dp[vgn] - dp[v1];
                if(v1 != lc) empty_tot += calc_empty(h[v1] - h[lc] - 1);
            } else {
                empty_tot += calc_empty(h[v] - h[lc]);
            }
        } else {
            // lca khong bat
            if(u_has && v_has) {
                int u1 = fth(u, lc, h[lc] + 1);
                int v1 = fth(v, lc, h[lc] + 1);
                empty_tot += calc_empty(h[u] - h[ugn]);
                empty_tot += dp[ugn] - dp[u1];
                empty_tot += calc_empty(h[v] - h[vgn]);
                empty_tot += dp[vgn] - dp[v1];
                ll mid_dis = (ll)h[u1] + h[v1] - 2LL * h[lc] - 1;
                empty_tot += calc_empty(mid_dis);
            } else if(u_has) {
                int u1 = fth(u, lc, h[lc] + 1);
                empty_tot += calc_empty(h[u] - h[ugn]);
                empty_tot += dp[ugn] - dp[u1];
                ll tail_dis = (ll)h[v] + h[u1] - 2LL * h[lc];
                empty_tot += calc_empty(tail_dis);
            } else {
                int v1 = fth(v, lc, h[lc] + 1);
                empty_tot += calc_empty(h[v] - h[vgn]);
                empty_tot += dp[vgn] - dp[v1];
                ll tail_dis = (ll)h[u] + h[v1] - 2LL * h[lc];
                empty_tot += calc_empty(tail_dis);
            }
        }

        ans[idx] = tot_all - empty_tot;
    }
    // rollback
    for(auto x : vcols[color]) {
        update(1, 1, n, tin[x], tout[x], 0);
        dp[x] = 0;
        for(int lg = 0; lg < 20; lg++)
            upen[lg][x] = 0;
    }
}

void solve() {
    dfs(1, 0);
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i <= n; i++)
            up[lg][i] = up[lg - 1][up[lg - 1][i]];
    memset(lazy, -1, sizeof(lazy));
    for(int col = 1; col < MAXX; col++)
        if(queries[col].size())
            handle(col);
    for(int i = 1; i <= q; i++)
        cout << ans[i] << '\n';
}

void read() {
    cin >> n >> q;
    for(int i = 1; i <= n; i++)
        cin >> a[i], vcols[a[i]].push_back(i);
    for(int i = 2; i <= n; i++) {
        int u;
        cin >> u;
        path[u].push_back(i);
        path[i].push_back(u);
    }
    for(int i = 1; i <= q; i++) {
        int u, v, z;
        cin >> u >> v >> z;
        queries[z].push_back({u, v, i});
    }
}

void file() {
    if(fopen("DATE.INP", "r")) {
        freopen("DATE.INP", "r", stdin);
        freopen("DATE.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}