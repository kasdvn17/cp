#include <bits/stdc++.h>
#define ll long long
#define int long long
#define MAXX 1002
#define MOD 1000000007
using namespace std;

ll n, res2;
int res = 0, dp[MAXX][MAXX][2], a[3 * MAXX];
int fact[3 * MAXX];

void solve() {
    dp[0][0][0] = 1;
    for(int i = 1; i < n; i++) {
        // xet canh nay
        for(int j = 0; j <= i; j++) {
            dp[i][j][0] = (dp[i - 1][j][0] + dp[i - 1][j][1]) % MOD;
            dp[i][j + 1][1] = ((2 * dp[i - 1][j][0]) % MOD + dp[i - 1][j][1]) % MOD;
        }
    }
    for(int i = 0; i < n; i++)
        a[i] = (dp[n - 1][i][0] + dp[n - 1][i][1]) % MOD;
    fact[0] = 1;
    for(int i = 1; i <= 2 * n; i++)
        fact[i] = (fact[i - 1] * i) % MOD;
    for(int i = 0; i < n; i++) {
        int v1 = 1;
        if(i & 1) v1 = -1;
        v1 = (v1 * a[i]) % MOD;
        v1 = (v1 * fact[n - i]) % MOD;
        res = (res + v1) % MOD;
        if(res < 0)
            res += MOD;
    }
    res2 = (ll)res;
    cout << res2;
}

void read() {
    cin >> n;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}