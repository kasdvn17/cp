#include <bits/stdc++.h>
#define MAXX 1000002
using namespace std;

struct Q {
    int u, v;
} queries[MAXX];

struct R {
    int l, r, idxq, minhei, vallhx;
};

int n, q, a[MAXX], res[MAXX], ge[MAXX];
int h[MAXX], sz[MAXX], up[20][MAXX];
int up2[20][MAXX], mxx[20][MAXX];
int cpos[MAXX], cid[MAXX], carr[MAXX], head[MAXX];
int chains = 1, poschains = 1;
vector<int> path[MAXX];
vector<R> ranges;

void dfs(int u, int p) {
    up[0][u] = p;
    h[u] = h[p] + 1;
    sz[u] = 1;
    for(auto v : path[u])
        if(v != p) {
            dfs(v, u);
            sz[u] += sz[v];
        }
}

int lca(int u, int v) {
    if(h[u] != h[v]) {
        if(h[u] < h[v])
            swap(u, v);
        int diff = h[u] - h[v];
        for(int k = __lg(diff); k >= 0; k--)
            if((diff >> k) & 1)
                u = up[k][u];
    }
    if(u == v)
        return u;
    for(int k = __lg(h[u]); k >= 0; k--)
        if(up[k][u] != up[k][v])
            u = up[k][u], v = up[k][v];
    return up[0][u];
}

void hld(int u, int p) {
    if(!head[chains]) head[chains] = u;
    cid[u] = chains;
    cpos[u] = poschains;
    carr[poschains] = u;
    poschains++;
    int big = 0;
    for(auto v : path[u])
        if(v != p && sz[v] > sz[big])
            big = v;
    if(big)
        hld(big, u);
    for(auto v : path[u])
        if(v != p && v != big)
            chains++, hld(v, u);
}

void solve() {
    dfs(1, 0);
    hld(1, 0);
    for(int i = 1; i <= n; i++)
        mxx[0][i] = (up[0][i] == 0 ? INT_MAX : a[up[0][i]]);
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i <= n; i++) {
            up[lg][i] = up[lg - 1][up[lg - 1][i]];
            mxx[lg][i] = max(mxx[lg - 1][i], mxx[lg - 1][up[lg - 1][i]]);
        }
    for(int i = 1; i <= n; i++) {
        int cur = i;
        for(int k = 19; k >= 0; k--)
            if(up[k][cur] != 0 && mxx[k][cur] <= a[i])
                cur = up[k][cur];
        up2[0][i] = up[0][cur];
        cur = i;
        for(int k = 19; k >= 0; k--)
            if(up[k][cur] != 0 && mxx[k][cur] < a[i])
                cur = up[k][cur];
        ge[i] = up[0][cur];
    }
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i <= n; i++)
            up2[lg][i] = up2[lg - 1][up2[lg - 1][i]];

    for(int i = 1; i <= q; i++) {
        res[i] = 1;
        int u = queries[i].u, v = queries[i].v, lc = lca(u, v);
        int hdu = h[u] - h[lc];
        int zz = a[u], tmp = u;
        for(int k = 19; k >= 0; k--)
            if((hdu >> k) & 1) {
                zz = max(zz, mxx[k][tmp]);
                tmp = up[k][tmp];
            }
        tmp = u;
        for(int k = 19; k >= 0; k--) {
            if(up2[k][tmp] != 0 && h[up2[k][tmp]] >= h[lc]) {
                res[i] += (1 << k);
                tmp = up2[k][tmp];
            }
        }
        tmp = v;
        while(cid[tmp] != cid[lc]) {
            ranges.push_back({cpos[head[cid[tmp]]], cpos[tmp], i, h[lc], zz});
            tmp = up[0][head[cid[tmp]]];
        }
        if(lc != tmp) {
            ranges.push_back({cpos[lc] + 1, cpos[tmp], i, h[lc], zz});
        }
    }
    for(auto [l, r, idxq, minhei, vallhx] : ranges) {
        for(int i = l; i <= r; i++) {
            int rev = carr[i], anc = ge[rev];
            if(a[rev] > vallhx && (anc == 0 || h[anc] < minhei))
                res[idxq]++;
        }
    }
    for(int i = 1; i <= q; i++)
        cout << res[i] << "\n";
}

void read() {
    cin >> n >> q;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
    for(int i = 1; i <= q; i++)
        cin >> queries[i].u >> queries[i].v;
}

void file() {
    if(fopen("TPEAK.INP", "r")) {
        freopen("TPEAK.INP", "r", stdin);
        freopen("TPEAK.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}