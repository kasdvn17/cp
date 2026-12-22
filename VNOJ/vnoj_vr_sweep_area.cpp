#include <bits/stdc++.h>
#define int long long
#define MAXX 1000005
#define INF 1000000000000000000
using namespace std;

struct Node {
    int valmin, slmin;
};

struct Q {
    int l, r, sign;
};

Node merge(Node x, Node y) {
    if(x.valmin == y.valmin) return {x.valmin, x.slmin + y.slmin};
    if(x.valmin < y.valmin) return x;
    return y;
}

int n, res, mxr, mxc;
Node seg[4 * MAXX];
int lazy[4 * MAXX];
vector<Q> queries[MAXX];

void fix(int idx, int l, int r) {
    if(!lazy[idx]) return;
    seg[idx].valmin += lazy[idx];
    if(l != r) {
        lazy[2 * idx] += lazy[idx];
        lazy[2 * idx + 1] += lazy[idx];
    }
    lazy[idx] = 0;
}

void build(int idx, int l, int r) {
    if(l == r) {
        seg[idx] = {0, 1};
        return;
    }
    int mid = (l + r) >> 1;
    build(2 * idx, l, mid);
    build(2 * idx + 1, mid + 1, r);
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
        return {INF, 0};
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return merge(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void solve() {
    build(1, 1, mxc);
    // cout << mxc << "\n";
    for(int i = 1; i <= mxr; i++) {
        // cout << "check: " << i << "\n";
        for(auto [l, r, sign] : queries[i])
            update(1, 1, mxc, l, r, sign);//, cout << l << " " << r << " " << sign << "\n";
        Node z = query(1, 1, mxc, 1, mxc);
        // cout << z.valmin << " " << z.slmin << "\n";
        if(z.valmin == 0) res += mxc - z.slmin;
    }
    cout << res;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++) {
        int x, y, u, v;
        cin >> x >> y >> u >> v;
        queries[x].push_back({y, v - 1, 1});
        queries[u].push_back({y, v - 1, -1});
        mxr = max(mxr, u + 1);
        mxc = max(mxc, v);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}