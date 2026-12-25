#include <bits/stdc++.h>
#define int long long
#define MAXX 500005
using namespace std;

struct CT {
    int t, x;
};

int n, res, d, w;
int mxt;
int seg[4 * MAXX], lazy[4 * MAXX];
CT a[MAXX];
vector<pair<int, int>> evs;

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
        return 0;
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return max(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void solve() {
    mxt += d - 1;
    // l <= x < l + w
    // s <= t < s + d
    // push event thi khi den 1 event phai remove khoi segtree truoc roi moi xet cac thang moi
    for(int i = 1; i <= n; i++) {
        evs.push_back({a[i].x, i});
        evs.push_back({a[i].x + w, -i});
    }
    sort(evs.begin(), evs.end());
    for(auto [_, idx] : evs) {
        if(idx < 0) {
            idx = -idx;
            // remove tu a[i].t => a[i].t + d - 1
            update(1, 1, mxt, a[idx].t, a[idx].t + d - 1, -1);
        } else {
            update(1, 1, mxt, a[idx].t, a[idx].t + d - 1, 1);
            res = max(res, query(1, 1, mxt, 1, mxt));
        }
    }
    cout << res;
}

void read() {
    cin >> n >> d >> w;
    for(int i = 1; i <= n; i++)
        cin >> a[i].t >> a[i].x, mxt = max(mxt, a[i].t);
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}