#include <bits/stdc++.h>
#define int long long
#define MAXX 502
using namespace std;

int n, m, dp[MAXX][MAXX];

void solve() {
    for(int r = 2; r <= n; r++)
        for(int l = r - 1; l >= 1; l--) {
            bool a = dp[l][r];
            dp[l][r] = 0;
            for(int k = l + 1; k < r; k++)
                dp[l][r] += min(dp[l][k], dp[k][r]);
            a |= dp[l][r];
            dp[l][r] += a;
        }
    cout << dp[1][n];
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        dp[u][v] = 1;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}