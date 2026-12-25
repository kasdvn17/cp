#include <bits/stdc++.h>
#define int long long
#define MAXX 300
#define MOD 1000000007
using namespace std;

struct S {
    int l, r, w;
};

int n, m, dp[MAXX][MAXX], ways[MAXX][MAXX];
S a[MAXX * MAXX];

void solve() {
    for(int i = 1; i <= n + 1; i++)
        for(int j = i; j >= 1; j--)
            dp[i][j] = 0, ways[i][j] = 1;
    for(int r = 1; r <= n; r++)
        for(int l = r - 1; l >= 1; l--) {
            // xet dp[l][r]
            // ko noi l
            dp[l][r] = dp[l + 1][r];
            ways[l][r] = ways[l + 1][r];
            // co noi l
            for(int i = 1; i <= m; i++) {
                auto [ql, qr, w] = a[i];
                if(ql != l)
                    continue;
                int tar = dp[ql + 1][qr - 1] + w + dp[qr + 1][r];
                if(qr > r)
                    continue;
                int nways = (ways[ql + 1][qr - 1] * ways[qr + 1][r]) % MOD;
                if(tar > dp[l][r])
                    dp[l][r] = tar, ways[l][r] = nways;
                else if(tar == dp[l][r])
                    ways[l][r] += nways;
                ways[l][r] %= MOD;
            }
            // cout << l << " " << r << " " << dp[l][r] << " " << ways[l][r] << "\n";
        }
    cout << dp[1][n] << " " << ways[1][n];
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++)
        cin >> a[i].l >> a[i].r >> a[i].w;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}

