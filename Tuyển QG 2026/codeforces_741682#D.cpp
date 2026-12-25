#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
#define INF 1000000000
using namespace std;

struct Node {
    int curmin, slmin;
};

int n, res, a[MAXX];
int seen[MAXX], lst[MAXX], lazy[4 * MAXX];
Node seg[4 * MAXX];

Node merge(Node x, Node y) {
    if(x.curmin == INF) return y;
    if(y.curmin == INF) return x;

    if(x.curmin == y.curmin) return {x.curmin, x.slmin + y.slmin};
    else if(x.curmin > y.curmin) return y;
    else return x;
}

void fix(int idx, int l, int r) {
    if(!lazy[idx])
        return;
    seg[idx].curmin += lazy[idx];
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

void update(int idx, int l, int r, int s, int e, int v) {
    fix(idx, l, r);
    if(l > e || r < s)
        return;
    if(l >= s && r <= e) {
        lazy[idx] += v;
        fix(idx, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, s, e, v);
    update(2 * idx + 1, mid + 1, r, s, e, v);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

Node query(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s) return {INF, INF};
    if(l >= s && r <= e) return seg[idx];
    int mid = (l + r) >> 1;
    return merge(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void solve() {
    build(1, 1, n);
    for(int i = 1; i <= n; i++) {
        lst[i] = seen[a[i]];
        seen[a[i]] = i;
    }
    for(int i = 1; i <= n; i++) {
        // tu lst[i] + 1 den i tat ca + 1
        // tu lst[lst[i]] + 1 den lst[i] tat ca -1
        // query tu 1 den i co bao nhieu so > 0
        update(1, 1, n, lst[i] + 1, i, 1);
        if(lst[i] != 0)
            update(1, 1, n, lst[lst[i]] + 1, lst[i], -1);
        Node v = query(1, 1, n, 1, i);
        // cout << v.curmin << " " << v.slmin << "\n";
        if(v.curmin == 0) res += v.slmin;
    }
    cout << 1ll * n * (n + 1) / 2 -  res;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

void file() {
    if(fopen("TASK.INP", "r")) {
        freopen("TASK.INP", "r", stdin);
        freopen("TASK.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}