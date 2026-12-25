#include <bits/stdc++.h>
#define MAXX 200005
using namespace std;

int n, q;
int par[MAXX], d[MAXX], sz[MAXX];
int chains = 1, poschains = 1, head[MAXX], cid[MAXX], cpos[MAXX], hlid[MAXX];
int st[4 * MAXX], lazy[4 * MAXX];
vector<int> path[MAXX];

void fix(int idx, int l, int r) {
    if(!lazy[idx])
        return;
    st[idx] = r - l + 1 - st[idx];
    if(l != r) {
        lazy[2 * idx] = (lazy[idx] ^ lazy[2 * idx]);
        lazy[2 * idx + 1] = (lazy[idx] ^ lazy[2 * idx + 1]);
    }
    lazy[idx] = 0;
}

int query(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s)
        return 0;
    if(l >= s && r <= e)
        return st[idx];
    int mid = (l + r) >> 1;
    return query(2 * idx, l, mid, s, e) + query(2 * idx + 1, mid + 1, r, s, e);
}

void update(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s)
        return;
    if(l >= s && r <= e) {
        lazy[idx] = (lazy[idx] ^ 1);
        fix(idx, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, s, e);
    update(2 * idx + 1, mid + 1, r, s, e);
    st[idx] = st[2 * idx] + st[2 * idx + 1];
}

void dfs(int x, int p) {
    sz[x] = 1;
    par[x] = p;
    for(auto v : path[x])
        if(v != p) {
            d[v] = d[x] + 1;
            dfs(v, x);
            sz[x] += sz[v];
        }
}

void hld(int x, int p) {
    if(!head[chains])
        head[chains] = x;
    cid[x] = chains;
    cpos[x] = poschains;
    hlid[poschains] = x;
    poschains++;
    int nxt = 0;
    for(auto v : path[x])
        if(v != p && sz[v] > sz[nxt])
            nxt = v;
    if(nxt)
        hld(nxt, x);
    for(auto v : path[x])
        if(v != p && v != nxt)
            chains++, hld(v, x);
}

void solve() {
    dfs(1, 0);
    hld(1, 0);
    while(q--) {
        int u, v;
        cin >> u >> v;
        while(cid[u] != cid[v]) {
            if(d[head[cid[u]]] < d[head[cid[v]]])
                swap(u, v);
            update(1, 1, n, cpos[head[cid[u]]], cpos[u]);
            u = par[head[cid[u]]];
        }
        if(d[u] > d[v])
            swap(u, v);
        if(u != v)
            update(1, 1, n, cpos[u] + 1, cpos[v]);
        cout << st[1] << "\n";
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
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}