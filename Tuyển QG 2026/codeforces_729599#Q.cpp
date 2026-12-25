#include <bits/stdc++.h>
#define int long long
#define MAXX 1000002
using namespace std;

int n, L, R, G;
int seg[4 * MAXX];
int a[MAXX], pf[MAXX], dpfmax[MAXX];
int dp[MAXX];

void build(int idx, int l, int r) {
    seg[idx] = -2e18;
    if(l == r)
        return;
    int mid = (l + r) >> 1;
    build(2 * idx, l, mid);
    build(2 * idx + 1, mid + 1, r);
}

void update(int idx, int l, int r, int pos, int val) {
    if(l > pos || r < pos)
        return;
    if(l == r) {
        seg[idx] = val;
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, pos, val);
    update(2 * idx + 1, mid + 1, r, pos, val);
    seg[idx] = max(seg[2 * idx], seg[2 * idx + 1]);
}

int query(int idx, int l, int r, int s, int e) {
    if(l > e || r < s)
        return -2e18;
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return max(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

// dp[i]: max{j: L <= i - j + 1 <= R}(pf[i] - pf[j - 1] + max{k: 1 -> j - G - 1}(dp[k]))

void solve() {
    for(int i = 1; i <= n; i++)
        pf[i] = pf[i - 1] + a[i];
    build(1, 1, n);
    for(int i = 1; i <= n; i++) {
        // L <= i - j + 1 <= R
        // L - i - 1 <= -j <= R - i - 1
        // i - L + 1 >= j >= i - R + 1
        update(1, 1, n, i, dpfmax[max(0ll, i - G - 1)] - pf[i - 1]);
        int low = i - R + 1, high = i - L + 1;
        int val = -1e18;
        if(i >= L && i <= R) val = 0;
        if(low <= high && high >= 1) val = query(1, 1, n, max(1ll, low), high);
        dp[i] = max({0ll, pf[i] + val});
        dpfmax[i] = max(dpfmax[i - 1], dp[i]);
        // cout << i << " " << dp[i] << " " << low << " " << high << " " << val << "\n";
    }
    cout << dpfmax[n];
}

void read() {
    cin >> n >> L >> R >> G;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}