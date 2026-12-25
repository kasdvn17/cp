#include <bits/stdc++.h>
#define int long long
#define MAXX 300005
using namespace std;

struct Node {
    int mx, slmx;
};

int n, a[MAXX], lazy[4 * MAXX];
Node seg[4 * MAXX];
int res = 0;
vector<int> path[MAXX];

Node merge(Node x, Node y) {
    if(x.mx == y.mx) return {x.mx, x.slmx + y.slmx};
    if(x.mx > y.mx) return x;
    return y;
}

void fix(int idx, int l, int r) {
    if(!lazy[idx])
        return;
    seg[idx].mx += lazy[idx];
    if(l != r) {
        lazy[2 * idx] += lazy[idx];
        lazy[2 * idx + 1] += lazy[idx];
    }
    lazy[idx] = 0;
}

void assign(int idx, int l, int r, int pos, int val) {
    fix(idx, l, r);
    if(l > pos || r < pos)
        return;
    if(l == r) {
        seg[idx] = {val, 1};
        return;
    }
    int mid = (l + r) >> 1;
    assign(2 * idx, l, mid, pos, val);
    assign(2 * idx + 1, mid + 1, r, pos, val);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

void update(int idx, int l, int r, int s, int e, int val) {
    fix(idx, l, r);
    if(l > e || r < s)
        return;
    if(l >= s && r <= e) {
        lazy[idx] += val;
        fix(idx, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, s, e, val);
    update(2 * idx + 1, mid + 1, r, s, e, val);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

Node query(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s)
        return {0, 0};
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return merge(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void solve() {
    for(int r = 1; r <= n; r++) {
        // cap nhat r - 1
        assign(1, 1, n, r, r);
        for(auto x : path[r])
            update(1, 1, n, 1, x, 1);
        Node vv = query(1, 1, n, 1, r);
        // cout << vv.mx << " " << vv.slmx << "\n";
        res += vv.slmx;
    }
    cout << res - 1;
}

void read() {
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        if(u > v) swap(u, v);
        path[v].push_back(u);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}