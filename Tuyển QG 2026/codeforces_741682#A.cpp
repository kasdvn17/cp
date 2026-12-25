#include <bits/stdc++.h>
#define ll long long
#define MAXX 400005
using namespace std;

struct Q {
    int type, l, r, x;
};

struct Node {
    ll mxdd;
    int len;
    ll sumlc, sumlt;
    ll lmxc, lmxt;
    ll rmxc, rmxt;
};

int n, q;
int a[MAXX], lazy[MAXX];
Q queries[MAXX];
Node seg[MAXX];

Node merge(Node x, Node y) {
    Node res;
    if(x.len == 0) return y;
    if(y.len == 0) return x;
    res.len = x.len + y.len;
    res.mxdd = max({x.mxdd, y.mxdd, x.rmxc + y.lmxt, x.rmxt + y.lmxc});
    if(x.len & 1) {
        res.sumlc = x.sumlc + y.sumlt;
        res.sumlt = x.sumlt + y.sumlc;
    } else {
        res.sumlc = x.sumlc + y.sumlc;
        res.sumlt = x.sumlt + y.sumlt;        
    }

    res.lmxc = x.lmxc;
    res.lmxt = x.lmxt;
    if(x.len & 1) {
        res.lmxc = max(res.lmxc, x.sumlc + y.lmxt);
        res.lmxt = max(res.lmxt, x.sumlt + y.lmxc);        
    } else {
        res.lmxc = max(res.lmxc, x.sumlc + y.lmxc);
        res.lmxt = max(res.lmxt, x.sumlt + y.lmxt);
    }
    
    // rmxc la ben phai cuoi la cong, rmxt la ben phai cuoi la tru
    res.rmxc = y.rmxc;
    res.rmxt = y.rmxt;
    if(y.len & 1) {
        // sumlc => ben phai cuoi la cong
        // sumlt => ben phai cuoi la tru
        res.rmxc = max(res.rmxc, x.rmxt + y.sumlc);
        res.rmxt = max(res.rmxt, x.rmxc + y.sumlt);
    } else {
        // sumlc => ben phai cuoi la tru
        // sumlt => ben phai cuoi la cong
        res.rmxc = max(res.rmxc, x.rmxc + y.sumlt);
        res.rmxt = max(res.rmxt, x.rmxt + y.sumlc);
    }

    return res;
}

void fix(int idx, int l, int r) {
    if(lazy[idx] == -1)
        return;
    
    seg[idx].mxdd = lazy[idx];
    seg[idx].lmxc = seg[idx].rmxc = lazy[idx];
    seg[idx].lmxt = seg[idx].rmxt = -lazy[idx];
    if(seg[idx].len & 1) {
        seg[idx].sumlc = lazy[idx];
        seg[idx].sumlt = -lazy[idx];
    } else {
        seg[idx].sumlc = 0;
        seg[idx].sumlt = 0;
    }

    if(l != r) {
        lazy[2 * idx] = lazy[idx];
        lazy[2 * idx + 1] = lazy[idx];
    }
    lazy[idx] = -1;
}

void build(int idx, int l, int r) {
    if(l == r) {
        seg[idx] = {a[l], 1, a[l], -a[l], a[l], -a[l], a[l], -a[l]};
        return;
    }
    int mid = (l + r) >> 1;
    build(2 * idx, l, mid);
    build(2 * idx + 1, mid + 1, r);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

Node query(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s)
        return {(int)-1e18, 0, 0, 0, 0, 0, 0, 0};
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return merge(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void assign(int idx, int l, int r, int pos, int val) {
    fix(idx, l, r);
    if(l > pos || r < pos)
        return;
    if(l == r) {
        seg[idx] = {val, 1, val, -val, val, -val, val, -val};
        return;
    }
    int mid = (l + r) >> 1;
    assign(2 * idx, l, mid, pos, val);
    assign(2 * idx + 1, mid + 1, r, pos, val);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

void update(int idx, int l, int r, int s, int e, int v) {
    fix(idx, l, r);
    if(l > e || r < s)
        return;
    if(l >= s && r <= e) {
        lazy[idx] = v;
        fix(idx, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, s, e, v);
    update(2 * idx + 1, mid + 1, r, s, e, v);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

void solve() {
    memset(lazy, -1, sizeof(lazy));
    build(1, 1, n);
    for(int i = 1; i <= q; i++) {
        auto [t, l, r, x] = queries[i];
        if(t == 1) assign(1, 1, n, l, x);
        else if(t == 2) update(1, 1, n, l, r, x);
        else cout << query(1, 1, n, l, r).mxdd << "\n";
    }
}

void read() {
    cin >> n >> q;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    for(int i = 1; i <= q; i++) {
        cin >> queries[i].type >> queries[i].l;
        if(queries[i].type == 1) cin >> queries[i].x;
        else if(queries[i].type == 2) cin >> queries[i].r >> queries[i].x;
        else if(queries[i].type == 3) cin >> queries[i].r;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}