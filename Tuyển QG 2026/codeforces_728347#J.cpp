#include <bits/stdc++.h>
#define MAXX 1000005
#define TOT 1000000
using namespace std;

struct Q {
    int l, r, idx;
};

int n, m, a[MAXX], bit[MAXX], bit2[MAXX], res[MAXX];
int active[MAXX], has[MAXX], nxt[MAXX];
Q queries[MAXX];

void update(int idx, int val) {
    while(idx <= a[n]) {
        bit[idx] += val;
        idx += idx & (-idx);
    }
}

int query(int idx) {
    int res = 0;
    while(idx > 0) {
        res += bit[idx];
        idx -= idx & (-idx);
    }
    return res;
}

void update2(int idx, int val) {
    while(idx <= n) {
        bit2[idx] = min(bit2[idx], val);
        idx += idx & (-idx);
    }
}

int query2(int idx) {
    int res = 1e9;
    while(idx > 0) {
        res = min(res, bit2[idx]);
        idx -= idx & (-idx);
    }
    return res;
}

bool cmp(Q x, Q y) {
    return x.l > y.l;
}

void solve() {
    sort(queries + 1, queries + m + 1, cmp);
    int curidx = 1;
    for(int i = 1; i <= n; i++)
        bit2[i] = 1e9, has[a[i]] = true;
    for(int i = a[n]; i >= 1; i--) {
        if(has[i + 1]) nxt[i] = i + 1;
        else nxt[i] = nxt[i + 1];
    }
    for(int i = n; i >= 1; i--) {
        if(!active[a[i]]) {
            for(int grp = 1; grp * a[i] <= a[n]; grp++) {
                int mn = grp * a[i];
                int mx = (grp + 1) * a[i] - 1;
                int aidx;
                if(mn == a[i]) aidx = nxt[mn];
                else aidx = nxt[mn - 1];
                if(aidx > mx || !active[aidx])
                    continue;
                update2(active[aidx], aidx - grp * a[i]);
            }
            active[a[i]] = i;
        }
        while(curidx <= m && queries[curidx].l == i) {
            res[queries[curidx].idx] = query2(queries[curidx].r);
            curidx++;
        }
    }
    for(int i = 1; i <= m; i++)
        cout << res[i] << "\n";
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    cin >> m;
    for(int i = 1; i <= m; i++)
        cin >> queries[i].l >> queries[i].r, queries[i].idx = i;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}