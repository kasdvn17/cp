#include <bits/stdc++.h>
#define MAXX 100005
using namespace std;

int n, q, val[MAXX];
int par[MAXX], d[MAXX], sz[MAXX];
int chains, poschains, head[MAXX], cid[MAXX], cpos[MAXX], hlid[MAXX];
int st[4 * MAXX], lazy[4 * MAXX];
vector<int> path[MAXX];

void fix(int id, int l, int r) {
	if(!lazy[id])
		return;
	st[id] += lazy[id];
	if(l != r) {
		lazy[2 * id] += lazy[id];
		lazy[2 * id + 1] += lazy[id];
	}
	lazy[id] = 0;
}

void build(int id, int l, int r) {
    if (l == r) {
        st[id] = val[hlid[l]];
        return;
    }
    int mid = (l + r) / 2;
    build(id * 2, l, mid);
    build(id * 2 + 1, mid + 1, r);
    st[id] = max(st[id * 2], st[id * 2 + 1]);
}

void update_seg(int id, int l, int r, int s, int e, int v) {
	fix(id, l, r);
	if(l > e || r < s)
		return;
    if (l >= s && r <= e) {
    	lazy[id] += v;
        fix(id, l, r);
        return;
    }
    int mid = (l + r) / 2;
    update_seg(id * 2, l, mid, s, e, v);
    update_seg(id * 2 + 1, mid + 1, r, s, e, v);
    st[id] = max(st[id * 2], st[id * 2 + 1]);
}

int query_seg(int id, int l, int r, int u, int v) {
	fix(id, l, r);
    if (v < l || u > r) return 0;
    if (u <= l && r <= v) return st[id];
    int mid = (l + r) / 2;
    return max(query_seg(id * 2, l, mid, u, v), query_seg(id * 2 + 1, mid + 1, r, u, v));
}

void dfs(int s, int p) {
    sz[s] = 1;
    par[s] = p;
    for(int v : path[s]) {
        if(v == p)
            continue;
        d[v] = d[s] + 1;
        dfs(v, s);
        sz[s] += sz[v];
    }
}

void hld(int s, int p) {
    if(!head[chains])
        head[chains] = s;
    cid[s] = chains;
    cpos[s] = poschains;
    hlid[poschains] = s;
    poschains++;
    int nxt = 0;
    for(auto xx : path[s])
        if(xx != p && sz[xx] > sz[nxt])
            nxt = xx;
    if(nxt)
        hld(nxt, s);
    for(auto xx : path[s])
        if(xx != p && xx != nxt)
            chains++, hld(xx, s);
}

void precompute() {
    poschains = chains = 1;
    dfs(1, 0);
    hld(1, 0);
    build(1, 1, n);
}

int lca(int u, int v) {
	while(cid[u] != cid[v]) {
		if(cid[u] > cid[v])
			u = par[head[cid[u]]];
		else
			v = par[head[cid[v]]];
	}
	if(d[u] < d[v])
		return u;
	else
		return v;
}

int ans() {
    return query_seg(1, 1, n, 1, n);
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    
    cin >> n >> q;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
    
    precompute();
    
    while(q--) {
        int type, u, v, x;
        cin >> type >> u >> v;
        int lc = lca(u, v);
        if(type == 0) x = 1;
        else x = -1;
        while(cid[u] != cid[lc])
            update_seg(1, 1, n, cpos[head[cid[u]]], cpos[u], x),
            u = par[head[cid[u]]];
        while(cid[v] != cid[lc])
            update_seg(1, 1, n, cpos[head[cid[v]]], cpos[v], x),
            v = par[head[cid[v]]];
        if(d[u] > d[v])
            swap(u, v);
        update_seg(1, 1, n, cpos[u], cpos[v], x);
        cout << ans() << "\n";
    }
}
