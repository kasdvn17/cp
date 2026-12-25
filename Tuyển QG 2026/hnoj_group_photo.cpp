#include <bits/stdc++.h>
#define MAXX 5002
using namespace std;

int n, a[MAXX], pos[MAXX];
int dp[MAXX]; // dp[i]: so thao tac de i thang dau thoa man
int inv[MAXX][MAXX]; // so inversions trong doan i j
int bit[MAXX];

void update(int idx, int val) {
    while(idx <= n) {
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

void solve() {
    for(int r = 1; r <= n; r++) {
        for(int v = 0; v <= n; v++)
            bit[v] = 0;
        int cur = 0;
        for(int l = r; l >= 1; l--) {
            cur += query(a[l]);
            update(a[l], 1);
            inv[l][r] = cur;
            cout << l << " " << r << " " << cur << "\n";
        }
    }
    cout << inv[1][5] << "\n";
    for(int i = 1; i <= n; i++)
        dp[i] = 1e9;
    for(int r = 1; r <= n; r++)
        for(int l = 1; l < r; l++)
            dp[r] = min(dp[r], dp[l - 1] + inv[l][r]);
    cout << dp[n];
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i], pos[a[i]] = i;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}