#include <bits/stdc++.h>
#define int long long
#define MAXX 1000002
using namespace std;

int n, m, res = 0, seg[4 * MAXX], lazy[4 * MAXX];
vector<pair<int, int>> segs[MAXX];

void fix(int idx, int l, int r) {
    if(!lazy[idx])
        return;
    seg[idx] += lazy[idx];
    if(l != r) {
        lazy[2 * idx] += lazy[idx];
        lazy[2 * idx + 1] += lazy[idx];
    }
    lazy[idx] = 0;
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
    seg[idx] = max(seg[2 * idx], seg[2 * idx + 1]);
}

int query(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s)
        return -1e18;
    if(l >= s && r <= e) return seg[idx];
    int mid = (l + r) >> 1;
    return max(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void solve() {
    int cur = 0;
    for(int r = 1; r <= n; r++) {
        // cout << "check: " << r << "\n";
        for(auto [l, w] : segs[r])
            update(1, 1, n, 1, l, w);//, cout << l << " " << w << "\n";
        int v = query(1, 1, n, 1, r);
        res = max(res, v);
    }
    cout << res;
}

void read() {
    cin >> m;
    for(int i = 1; i <= m; i++) {
        int l, r, w;
        cin >> l >> r >> w;
        n = max(n, r);
        segs[r].push_back({l, w});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}