#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, L, R;
int a[MAXX], found[MAXX], dp[MAXX], seg[4 * MAXX], lazy[4 * MAXX];
stack<int> stmx, stmn;

void build(int idx, int l, int r) {
    seg[idx] = 1e18;
    if(l == r)
        return;
    int mid = (l + r) >> 1;
    build(2 * idx, l, mid);
    build(2 * idx + 1, mid + 1, r);
}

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

void sett(int idx, int l, int r, int pos, int val) {
    fix(idx, l, r);
    if(l > pos || r < pos)
        return;
    if(l == r) {
        seg[idx] = val;
        return;
    }
    int mid = (l + r) >> 1;
    sett(2 * idx, l, mid, pos, val);
    sett(2 * idx + 1, mid + 1, r, pos, val);
    seg[idx] = min(seg[2 * idx], seg[2 * idx + 1]);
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
    seg[idx] = min(seg[2 * idx], seg[2 * idx + 1]);
}

int query(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s)
        return 1e18;
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return min(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void solve() {
    for(int i = 1; i <= n; i++)
        dp[i] = 1e18;
    dp[0] = 0;
    build(1, 0, n);
    sett(1, 0, n, 0, 0);
    for(int i = 1; i <= n; i++) {
        while(stmx.size() && a[stmx.top()] <= a[i]) {
            int idx = stmx.top();
            stmx.pop();
            int nxt = stmx.size() ? stmx.top() : 0;
            update(1, 0, n, nxt, idx - 1, a[i] - a[idx]);
        }
        stmx.push(i);
        while(stmn.size() && a[stmn.top()] >= a[i]) {
            int idx = stmn.top();
            stmn.pop();
            int nxt = stmn.size() ? stmn.top() : 0;
            update(1, 0, n, nxt, idx - 1, a[idx] - a[i]);
        }
        stmn.push(i);
        if(i >= L) {
            found[i] = true;
            dp[i] = query(1, 0, n, max(0ll, i - R), i - L);
            sett(1, 0, n, i, dp[i]);
        }
    }
    if(!found[n] || dp[n] > 2e14) cout << -1;
    else cout << dp[n];
}

void read() {
    cin >> n >> L >> R;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}