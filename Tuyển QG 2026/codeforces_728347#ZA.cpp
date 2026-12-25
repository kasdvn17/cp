#include <bits/stdc++.h>
#define MAXX 300005
using namespace std;

int n, q, res[MAXX];
int bit[MAXX], bit2[MAXX];
int a[MAXX], nxt[MAXX];
vector<pair<int, int>> queries[MAXX];

void update(int idx, int val) {
    while(idx <= n) {
        bit[idx] += val;
        idx += idx & (-idx);
    }
}

void update2(int idx, int val) {
    while(idx <= n) {
        bit2[idx] = max(bit2[idx], val);
        idx += idx & (-idx);
    }
}

int query2(int idx) {
    int res = 0;
    while(idx > 0) {
        res = max(res, bit2[idx]);
        idx -= idx & (-idx);
    }
    return res;
}

int query(int idx) {
    int res = 0;
    while(idx > 0) {
        res += bit[idx];
        idx -= idx & (-idx);
    }
    return res;
}

void solve() {
    for(int i = 1; i <= n; i++)
        bit[i] = bit2[i] = 0;
    nxt[1] = nxt[n] = n + 1;
    for(int i = n; i >= 2; i--) {
        int lo = i + 1, hi = n;
        nxt[i] = n + 1;
        while(lo <= hi) {
            int mid = (lo + hi) >> 1;
            if(a[mid] - a[i] >= a[i] - a[i - 1]) nxt[i] = mid, hi = mid - 1;
            else lo = mid + 1;
        }
        // nxt[i] = max cac nxt tu i + 1 den nxt[i] - 1
        if(nxt[i] - 1 > i)
            nxt[i] = max(nxt[i], query2(nxt[i] - 1));
        update2(i, nxt[i]);
    }
    // query la dem tu l + 1 den r - 1 co bao nhieu nxt[i] <= r
    int iq = 1;
    for(int l = n; l >= 1; l--) {
        for(auto [r, idx] : queries[l])
            res[idx] = r - l + 1 - query(r);
        if(nxt[l] <= n) update(nxt[l], 1);
    }
    for(int i = 1; i <= q; i++)
        cout << res[i] << "\n";
}

void read() {
    cin >> n >> q;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        queries[i].clear();
    }
    for(int i = 1; i <= q; i++) {
        int l, r;
        cin >> l >> r;
        queries[l].push_back({r, i});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t;
    cin >> t;
    while(t--) {
        read();
        solve();
    }
}